#include <Wt/Auth/AuthService.h>
#include <Wt/Auth/HashFunction.h>
#include <Wt/Auth/Identity.h>
#include <Wt/Auth/PasswordService.h>
#include <Wt/Auth/PasswordVerifier.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>
#include <regex>

#include "authSession.h"
#include "database.h"
#include "user.h"

namespace {

class CredentialSecurityIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        database = std::make_unique<Database>(":memory:");
        database->createTables();

        authSession = std::make_unique<AuthSession>(*database);
        authSession->createTables();
    }

    void TearDown() override
    {
        authSession.reset();
        database.reset();
    }

    Wt::Auth::User createTestUser(const std::string& email, const std::string& password, Role role)
    {
        Wt::Dbo::Transaction t(*authSession);

        auto user = authSession->add(std::make_unique<User>(
            "user_" + email, "Test User", email, role));

        Wt::Auth::User authUser = authSession->users().registerNew();
        authUser.addIdentity(Wt::Auth::Identity::LoginName, email);

        AuthSession::passwordAuth().updatePassword(authUser, password);

        auto authInfo = authSession->find<AuthInfo>()
                            .where("id = ?")
                            .bind(std::stol(authUser.id()))
                            .resultValue();
        if (authInfo) {
            authInfo.modify()->setUser(user);
        }

        t.commit();
        return authUser;
    }

    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

TEST_F(CredentialSecurityIntegrationTest, PasswordsAreHashed)
{
    const std::string testEmail = "hashtest@example.com";
    const std::string plaintextPassword = "MySecurePassword123!";

    Wt::Auth::User authUser = createTestUser(testEmail, plaintextPassword, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo) << "AuthInfo should exist";

    std::string storedHash = authInfo->passwordHash();
    EXPECT_NE(plaintextPassword, storedHash)
        << "Stored password should not be plaintext";

    EXPECT_FALSE(storedHash.empty())
        << "Password hash should not be empty";

    t.commit();
}

TEST_F(CredentialSecurityIntegrationTest, BCryptHashingIsUsed)
{
    const std::string testEmail = "bcrypttest@example.com";
    const std::string plaintextPassword = "BCryptTestPass456!";

    Wt::Auth::User authUser = createTestUser(testEmail, plaintextPassword, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo);

    std::string storedHash = authInfo->passwordHash();

    std::regex bcryptPattern("^\\$2[aby]?\\$\\d{2}\\$.*");
    EXPECT_TRUE(std::regex_match(storedHash, bcryptPattern))
        << "Password should be hashed with BCrypt. Got: " << storedHash;

    t.commit();
}

TEST_F(CredentialSecurityIntegrationTest, PasswordsAreSalted)
{
    const std::string samePassword = "SamePassword123!";

    Wt::Auth::User authUser1 = createTestUser("user1@example.com", samePassword, Role::Member);
    Wt::Auth::User authUser2 = createTestUser("user2@example.com", samePassword, Role::Member);

    ASSERT_TRUE(authUser1.isValid());
    ASSERT_TRUE(authUser2.isValid());

    Wt::Dbo::Transaction t(*authSession);

    auto authInfo1 = authSession->find<AuthInfo>()
                         .where("id = ?")
                         .bind(std::stol(authUser1.id()))
                         .resultValue();
    auto authInfo2 = authSession->find<AuthInfo>()
                         .where("id = ?")
                         .bind(std::stol(authUser2.id()))
                         .resultValue();

    ASSERT_TRUE(authInfo1);
    ASSERT_TRUE(authInfo2);

    std::string hash1 = authInfo1->passwordHash();
    std::string hash2 = authInfo2->passwordHash();

    EXPECT_NE(hash1, hash2)
        << "Same password should produce different hashes due to salting";

    t.commit();
}

TEST_F(CredentialSecurityIntegrationTest, PlaintextPasswordCannotBeRetrieved)
{
    const std::string testEmail = "retrieve@example.com";
    const std::string plaintextPassword = "CannotRetrieveMe789!";

    Wt::Auth::User authUser = createTestUser(testEmail, plaintextPassword, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    Wt::Dbo::Transaction t(*authSession);

    auto user = authSession->find<User>()
                    .where("email = ?")
                    .bind(testEmail)
                    .resultValue();
    ASSERT_TRUE(user);

    std::string userPasswordField = user->getPassword();
    EXPECT_NE(plaintextPassword, userPasswordField)
        << "User table should not store plaintext password";

    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo);

    std::string authPasswordHash = authInfo->passwordHash();
    EXPECT_NE(plaintextPassword, authPasswordHash)
        << "AuthInfo should not store plaintext password";

    t.commit();
}

TEST_F(CredentialSecurityIntegrationTest, PasswordVerificationWorksWithHash)
{
    const std::string testEmail = "verify@example.com";
    const std::string correctPassword = "CorrectPass123!";
    const std::string wrongPassword = "WrongPass456!";

    Wt::Auth::User authUser = createTestUser(testEmail, correctPassword, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    auto correctResult = AuthSession::passwordAuth().verifyPassword(authUser, correctPassword);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, correctResult)
        << "Correct password should verify successfully";

    auto wrongResult = AuthSession::passwordAuth().verifyPassword(authUser, wrongPassword);
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, wrongResult)
        << "Wrong password should fail verification";
}

TEST_F(CredentialSecurityIntegrationTest, PasswordHashHasSufficientLength)
{
    const std::string testEmail = "length@example.com";
    const std::string password = "LengthTest123!";

    Wt::Auth::User authUser = createTestUser(testEmail, password, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo);

    std::string storedHash = authInfo->passwordHash();

    EXPECT_EQ(60U, storedHash.length())
        << "BCrypt hash should be 60 characters. Got: " << storedHash.length();

    t.commit();
}

TEST_F(CredentialSecurityIntegrationTest, EmptyPasswordHandling)
{
    const std::string testEmail = "emptypass@example.com";
    const std::string emptyPassword = "";
    const std::string validPassword = "ValidPass123!";

    Wt::Auth::User authUser = createTestUser(testEmail, validPassword, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, validPassword);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, result);

    auto emptyResult = AuthSession::passwordAuth().verifyPassword(authUser, emptyPassword);
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, emptyResult)
        << "Empty password should not be accepted";
}

TEST_F(CredentialSecurityIntegrationTest, PasswordNotExposedInAuthUser)
{
    const std::string testEmail = "noexpose@example.com";
    const std::string password = "SecretPass123!";

    Wt::Auth::User authUser = createTestUser(testEmail, password, Role::Member);
    ASSERT_TRUE(authUser.isValid());

    std::string userId = authUser.id();
    EXPECT_FALSE(userId.empty()) << "User ID should be accessible";

    Wt::WString identity = authUser.identity(Wt::Auth::Identity::LoginName);
    EXPECT_EQ(testEmail, identity.toUTF8()) << "Identity should be email, not password";
    EXPECT_NE(password, identity.toUTF8()) << "Identity should not be password";
}

} // namespace
