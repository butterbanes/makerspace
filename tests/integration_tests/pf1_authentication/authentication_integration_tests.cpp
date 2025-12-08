#include <Wt/Auth/AuthService.h>
#include <Wt/Auth/HashFunction.h>
#include <Wt/Auth/Identity.h>
#include <Wt/Auth/PasswordService.h>
#include <Wt/Auth/PasswordStrengthValidator.h>
#include <Wt/Auth/PasswordVerifier.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>

#include "authSession.h"
#include "database.h"
#include "user.h"

namespace {

class AuthenticationIntegrationTest : public ::testing::Test {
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

        auto authInfo = authSession->find<AuthInfo>().where("id = ?").bind(std::stol(authUser.id())).resultValue();
        if (authInfo) {
            authInfo.modify()->setUser(user);
        }

        t.commit();
    }

    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

TEST_F(AuthenticationIntegrationTest, EmailRequiredForAuthentication)
{
    const std::string testEmail = "testuser@example.com";
    const std::string testPassword = "SecurePass123!";

    createTestUser(testEmail, testPassword, Role::Member);

    Wt::Dbo::Transaction t(*authSession);
    auto user = authSession->find<User>().where("email = ?").bind(testEmail).resultValue();
    ASSERT_TRUE(user) << "User should be created in database";
    EXPECT_EQ(testEmail, user->getEmail()) << "User email should match";
    t.commit();

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, testEmail);
    EXPECT_TRUE(authUser.isValid()) << "Auth user should exist with email identity";
}

TEST_F(AuthenticationIntegrationTest, PasswordRequiredForAuthentication)
{
    const std::string testEmail = "passwordtest@example.com";
    const std::string testPassword = "SecurePass456!";

    createTestUser(testEmail, testPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, testEmail);
    ASSERT_TRUE(authUser.isValid()) << "Auth user should exist";

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, testPassword);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Correct password should be validated";
}

TEST_F(AuthenticationIntegrationTest, SuccessfulAuthenticationWithEmailAndPassword)
{
    const std::string testEmail = "successauth@example.com";
    const std::string testPassword = "ValidPass789!";

    createTestUser(testEmail, testPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, testEmail);
    ASSERT_TRUE(authUser.isValid()) << "User should be found by email";

    auto passwordResult = AuthSession::passwordAuth().verifyPassword(authUser, testPassword);
    ASSERT_EQ(Wt::Auth::PasswordResult::PasswordValid, passwordResult)
        << "Password should be valid";

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo) << "AuthInfo should exist";

    auto user = authInfo->user();
    ASSERT_TRUE(user) << "User should be linked to AuthInfo";
    EXPECT_EQ(testEmail, user->getEmail()) << "Retrieved user should have correct email";
    t.commit();
}

TEST_F(AuthenticationIntegrationTest, AuthenticationFailsWithoutValidEmail)
{
    const std::string testEmail = "realuser@example.com";
    const std::string testPassword = "RealPass123!";

    createTestUser(testEmail, testPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "nonexistent@example.com");

    EXPECT_FALSE(authUser.isValid())
        << "Should not find user with non-existent email";
}

TEST_F(AuthenticationIntegrationTest, AuthenticationFailsWithWrongPassword)
{
    const std::string testEmail = "wrongpass@example.com";
    const std::string testPassword = "CorrectPass123!";

    createTestUser(testEmail, testPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, testEmail);
    ASSERT_TRUE(authUser.isValid()) << "User should exist";

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, "WrongPassword!");
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Wrong password should not be validated";
}

TEST_F(AuthenticationIntegrationTest, AdminUserAuthentication)
{
    const std::string adminEmail = "admin@example.com";
    const std::string adminPassword = "AdminPass123!";

    createTestUser(adminEmail, adminPassword, Role::Admin);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, adminEmail);
    ASSERT_TRUE(authUser.isValid()) << "Admin user should exist";

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, adminPassword);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Admin password should be valid";

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo);
    auto user = authInfo->user();
    ASSERT_TRUE(user);
    EXPECT_TRUE(user->isAdmin()) << "User should have admin role";
    t.commit();
}

TEST_F(AuthenticationIntegrationTest, MemberUserAuthentication)
{
    const std::string memberEmail = "member@example.com";
    const std::string memberPassword = "MemberPass123!";

    createTestUser(memberEmail, memberPassword, Role::Member);

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, memberEmail);
    ASSERT_TRUE(authUser.isValid()) << "Member user should exist";

    auto result = AuthSession::passwordAuth().verifyPassword(authUser, memberPassword);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, result)
        << "Member password should be valid";

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    ASSERT_TRUE(authInfo);
    auto user = authInfo->user();
    ASSERT_TRUE(user);
    EXPECT_FALSE(user->isAdmin()) << "User should have member role (not admin)";
    t.commit();
}

} // namespace
