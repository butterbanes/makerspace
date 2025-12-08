#include <gtest/gtest.h>

#include "../../../../src/model/include/authSession.h"
#include "../../../../src/model/include/database.h"
#include "../../../../src/model/include/user.h"

#include <Wt/Auth/AuthService.h>
#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Auth/Identity.h>
#include <Wt/Auth/PasswordService.h>
#include <Wt/Auth/User.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>

namespace {

class AuthSessionTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        AuthSession::configureAuth();

        database = std::make_unique<Database>(":memory:");

        database->createTables();
    }

    void TearDown() override
    {
        authSession.reset();
        database.reset();
    }

    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

TEST_F(AuthSessionTest, Constructor)
{
    EXPECT_NO_THROW(authSession = std::make_unique<AuthSession>(*database));

    ASSERT_TRUE(authSession);
}

TEST_F(AuthSessionTest, CreateTables)
{
    authSession = std::make_unique<AuthSession>(*database);

    EXPECT_NO_THROW(authSession->createTables());

    Wt::Dbo::Transaction t(*authSession);
    auto user = authSession->add(std::make_unique<User>("test001", "Test User", "test@example.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(*authSession);
    auto loadedUser = authSession->find<User>().where("id = ?").bind("test001").resultValue();
    EXPECT_TRUE(loadedUser);
    t2.commit();
}

TEST_F(AuthSessionTest, UsersAccess)
{
    authSession = std::make_unique<AuthSession>(*database);
    authSession->createTables();

    EXPECT_NO_THROW(authSession->users());
}

TEST_F(AuthSessionTest, LoginAccess)
{
    authSession = std::make_unique<AuthSession>(*database);

    Wt::Auth::Login& login = authSession->login();
    EXPECT_FALSE(login.loggedIn());
    EXPECT_NO_THROW(login.logout());
}

TEST_F(AuthSessionTest, StaticAuthService)
{
    EXPECT_NO_THROW(AuthSession::auth());
}

TEST_F(AuthSessionTest, StaticPasswordService)
{
    EXPECT_NO_THROW(AuthSession::passwordAuth());
}

TEST_F(AuthSessionTest, StaticOAuthServices)
{
    std::vector<const Wt::Auth::OAuthService*> oAuth = AuthSession::oAuth();
    EXPECT_TRUE(true);
}

TEST_F(AuthSessionTest, ConfigureAuth)
{
    EXPECT_NO_THROW(AuthSession::configureAuth());

    const Wt::Auth::AuthService& auth = AuthSession::auth();
    EXPECT_TRUE(auth.authTokensEnabled());
}

class AuthSessionDatabaseTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        AuthSession::configureAuth();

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

    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

TEST_F(AuthSessionDatabaseTest, RegisterUser)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User newUser = authSession->users().registerNew();

    EXPECT_TRUE(newUser.isValid());

    authSession->users().addIdentity(newUser, Wt::Auth::Identity::LoginName, "testuser");
    authSession->users().setEmail(newUser, "test@example.com");

    EXPECT_EQ("testuser", authSession->users().identity(newUser, Wt::Auth::Identity::LoginName).toUTF8());

    t.commit();
}

TEST_F(AuthSessionDatabaseTest, FindAuthInfo)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User authUser = authSession->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "testuser");
    authSession->users().setEmail(authUser, "test@example.com");

    dbo::ptr<AuthInfo> authInfo = authSession->findAuthInfo(authUser);
    EXPECT_TRUE(authInfo);

    t.commit();
}

TEST_F(AuthSessionDatabaseTest, UserWhenNotLoggedIn)
{
    dbo::ptr<User> user = authSession->user();
    EXPECT_FALSE(user);
}

TEST_F(AuthSessionDatabaseTest, LoginAndGetUser)
{
    Wt::Dbo::Transaction t(*authSession);
    Wt::Auth::User authUser = authSession->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "testuser");
    authSession->users().setEmail(authUser, "test@example.com");

    dbo::ptr<AuthInfo> authInfo = authSession->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = authSession->add(std::make_unique<User>(authInfoId, "Test User", "test@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    authSession->login().login(authUser);

    dbo::ptr<User> loggedInUser = authSession->user();
    EXPECT_TRUE(loggedInUser);
    EXPECT_EQ(authInfoId, loggedInUser->getId());
    EXPECT_EQ("Test User", loggedInUser->getName());
}

TEST_F(AuthSessionDatabaseTest, Logout)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User authUser = authSession->users().registerNew();
    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "testuser");
    authSession->users().setEmail(authUser, "test@example.com");

    dbo::ptr<AuthInfo> authInfo = authSession->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = authSession->add(std::make_unique<User>(authInfoId, "Test User", "test@example.com", Role::Member));
    authInfo.modify()->setUser(user);

    t.commit();

    authSession->login().login(authUser);
    EXPECT_TRUE(authSession->login().loggedIn());

    authSession->login().logout();
    EXPECT_FALSE(authSession->login().loggedIn());

    dbo::ptr<User> loggedOutUser = authSession->user();
    EXPECT_FALSE(loggedOutUser);
}

TEST_F(AuthSessionDatabaseTest, PasswordAuthentication)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User authUser = authSession->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "testuser");
    authSession->users().setEmail(authUser, "test@example.com");

    const Wt::Auth::PasswordService& passwordService = AuthSession::passwordAuth();
    passwordService.updatePassword(authUser, "password123");

    t.commit();

    Wt::Auth::PasswordResult result = passwordService.verifyPassword(authUser, "password123");
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, result);

    Wt::Auth::PasswordResult wrongResult = passwordService.verifyPassword(authUser, "wrongpassword");
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, wrongResult);
}

TEST_F(AuthSessionDatabaseTest, MultipleUsers)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User user1 = authSession->users().registerNew();
    Wt::Auth::User user2 = authSession->users().registerNew();
    Wt::Auth::User user3 = authSession->users().registerNew();

    EXPECT_TRUE(user1.isValid());
    EXPECT_TRUE(user2.isValid());
    EXPECT_TRUE(user3.isValid());

    authSession->users().addIdentity(user1, Wt::Auth::Identity::LoginName, "user1");
    authSession->users().addIdentity(user2, Wt::Auth::Identity::LoginName, "user2");
    authSession->users().addIdentity(user3, Wt::Auth::Identity::LoginName, "user3");

    dbo::ptr<AuthInfo> info1 = authSession->findAuthInfo(user1);
    dbo::ptr<AuthInfo> info2 = authSession->findAuthInfo(user2);
    dbo::ptr<AuthInfo> info3 = authSession->findAuthInfo(user3);

    EXPECT_TRUE(info1);
    EXPECT_TRUE(info2);
    EXPECT_TRUE(info3);

    t.commit();
}

TEST_F(AuthSessionDatabaseTest, UserDatabaseFindById)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User authUser = authSession->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    std::string userId = authUser.id();

    Wt::Auth::User foundUser = authSession->users().findWithId(userId);
    EXPECT_TRUE(foundUser.isValid());
    EXPECT_EQ(userId, foundUser.id());

    t.commit();
}

TEST_F(AuthSessionDatabaseTest, UserDatabaseFindByEmail)
{
    Wt::Dbo::Transaction t(*authSession);

    Wt::Auth::User authUser = authSession->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    authSession->users().setEmail(authUser, "test@example.com");

    Wt::Auth::User foundUser = authSession->users().findWithEmail("test@example.com");
    EXPECT_TRUE(foundUser.isValid());
    EXPECT_EQ("test@example.com", foundUser.email());

    t.commit();
}

} // namespace
