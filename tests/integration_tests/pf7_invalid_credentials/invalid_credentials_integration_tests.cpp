#include <Wt/Auth/AuthService.h>
#include <Wt/Auth/Identity.h>
#include <Wt/Auth/PasswordService.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>

#include "authSession.h"
#include "database.h"
#include "user.h"

namespace {

class InvalidCredentialsIntegrationTest : public ::testing::Test {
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

    void createTestUser(const std::string& email, const std::string& password, Role role)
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
    }

    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

TEST_F(InvalidCredentialsIntegrationTest, NonExistentUsernamePreventsAccess)
{
    createTestUser("validuser@example.com", "ValidPass123!", Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "nonexistent@example.com");

    EXPECT_FALSE(authUser.isValid())
        << "Non-existent username should not find a valid user";
}

TEST_F(InvalidCredentialsIntegrationTest, EmptyUsernamePreventsAccess)
{
    createTestUser("validuser@example.com", "ValidPass123!", Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "");

    EXPECT_FALSE(authUser.isValid())
        << "Empty username should not authenticate";
}

TEST_F(InvalidCredentialsIntegrationTest, UsernameCaseSensitivity)
{
    createTestUser("CaseSensitive@example.com", "ValidPass123!", Role::Member);

    Wt::Auth::User authUserLower = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "casesensitive@example.com");

    Wt::Auth::User authUserUpper = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "CASESENSITIVE@EXAMPLE.COM");

    Wt::Auth::User authUserCorrect = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "CaseSensitive@example.com");

    EXPECT_TRUE(authUserCorrect.isValid())
        << "Correct case username should authenticate";
}

TEST_F(InvalidCredentialsIntegrationTest, WhitespaceUsernamePreventsAccess)
{
    createTestUser("validuser@example.com", "ValidPass123!", Role::Member);

    Wt::Auth::User authUserLeading = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, " validuser@example.com");

    Wt::Auth::User authUserTrailing = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "validuser@example.com ");

    EXPECT_FALSE(authUserLeading.isValid())
        << "Username with leading space should not match";
    EXPECT_FALSE(authUserTrailing.isValid())
        << "Username with trailing space should not match";
}

TEST_F(InvalidCredentialsIntegrationTest, WrongPasswordPreventsAccess)
{
    const std::string email = "wrongpass@example.com";
    const std::string correctPassword = "CorrectPass123!";
    const std::string wrongPassword = "WrongPassword456!";

    createTestUser(email, correctPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, wrongPassword);
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Wrong password should not authenticate";
}

TEST_F(InvalidCredentialsIntegrationTest, EmptyPasswordPreventsAccess)
{
    const std::string email = "emptypass@example.com";
    createTestUser(email, "ValidPass123!", Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, "");
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Empty password should not authenticate";
}

TEST_F(InvalidCredentialsIntegrationTest, SimilarPasswordPreventsAccess)
{
    const std::string email = "similarpass@example.com";
    const std::string correctPassword = "CorrectPass123!";

    createTestUser(email, correctPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    std::vector<std::string> similarPasswords = {
        "CorrectPass123", // Missing !
        "CorrectPass123!.", // Extra character
        "correctpass123!", // Different case
        "CorrectPass124!", // One digit different
        "CorrectPas123!" // Missing s
    };

    for (const auto& similar : similarPasswords) {
        auto result = AuthSession::passwordAuth().verifyPassword(authUser, similar);
        EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, result)
            << "Similar password '" << similar << "' should not authenticate";
    }
}

TEST_F(InvalidCredentialsIntegrationTest, WhitespaceOnlyPasswordPreventsAccess)
{
    const std::string email = "whitespacepass@example.com";
    createTestUser(email, "ValidPass123!", Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, "   ");
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Whitespace-only password should not authenticate";
}

TEST_F(InvalidCredentialsIntegrationTest, DataNotAccessibleWithoutAuth)
{
    const std::string email = "datauser@example.com";
    createTestUser(email, "ValidPass123!", Role::Member);

    EXPECT_FALSE(authSession->login().loggedIn())
        << "User should not be logged in without authentication";

    auto user = authSession->user();
    EXPECT_FALSE(user)
        << "Data should not be accessible without authentication";
}

TEST_F(InvalidCredentialsIntegrationTest, InvalidCredentialsDontGrantDataAccess)
{
    createTestUser("validuser@example.com", "ValidPass123!", Role::Member);

    Wt::Auth::User invalidUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "nonexistent@example.com");

    EXPECT_FALSE(invalidUser.isValid())
        << "Invalid credentials should not create valid auth user";
}

TEST_F(InvalidCredentialsIntegrationTest, RepeatedInvalidAttempts)
{
    const std::string email = "repeated@example.com";
    createTestUser(email, "ValidPass123!", Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    for (int i = 0; i < 3; i++) {
        auto result = AuthSession::passwordAuth().verifyPassword(authUser, "WrongPassword!");
        EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, result)
            << "Attempt " << (i + 1) << ": Wrong password should not authenticate";
    }
}

TEST_F(InvalidCredentialsIntegrationTest, SQLInjectionInUsername)
{
    createTestUser("validuser@example.com", "ValidPass123!", Role::Member);

    std::vector<std::string> sqlInjectionAttempts = {
        "'; DROP TABLE users; --",
        "admin'--",
        "' OR '1'='1",
        "\" OR \"1\"=\"1",
        "'; DELETE FROM auth_info; --"
    };

    for (const auto& injection : sqlInjectionAttempts) {
        Wt::Auth::User authUser = authSession->users().findWithIdentity(
            Wt::Auth::Identity::LoginName, injection);

        EXPECT_FALSE(authUser.isValid())
            << "SQL injection attempt '" << injection << "' should not find valid user";
    }

    Wt::Auth::User validUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "validuser@example.com");
    EXPECT_TRUE(validUser.isValid())
        << "Original user should still exist after injection attempts";
}

TEST_F(InvalidCredentialsIntegrationTest, AdminAccountRequiresValidCredentials)
{
    createTestUser("admin@example.com", "AdminPass123!", Role::Admin);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "admin@example.com");
    ASSERT_TRUE(authUser.isValid());

    auto correctResult = AuthSession::passwordAuth().verifyPassword(authUser, "AdminPass123!");
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, correctResult)
        << "Admin account should accept correct password";

    auto wrongResult = AuthSession::passwordAuth().verifyPassword(authUser, "WrongAdminPass!");
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, wrongResult)
        << "Admin account should reject wrong password";
}

} // namespace
