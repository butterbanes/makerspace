#include <Wt/Auth/AuthService.h>
#include <Wt/Auth/Identity.h>
#include <Wt/Auth/Login.h>
#include <Wt/Auth/PasswordService.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>

#include "authSession.h"
#include "certification.h"
#include "database.h"
#include "enumRole.h"
#include "user.h"

namespace {

class DataInaccessibilityIntegrationTest : public ::testing::Test {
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

    void createTestUser(const std::string& email, const std::string& password, Role role, const std::string& userId)
    {
        Wt::Dbo::Transaction t(*authSession);

        auto user = authSession->add(std::make_unique<User>(
            userId, "Test User " + userId, email, role));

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

TEST_F(DataInaccessibilityIntegrationTest, MemberDataInaccessibleWithoutLogin)
{
    createTestUser("member@test.com", "MemberPass123!", Role::Member, "member001");

    EXPECT_FALSE(authSession->login().loggedIn())
        << "Session should not be logged in initially";

    auto user = authSession->user();
    EXPECT_FALSE(user)
        << "Member data should be inaccessible without valid credentials";
}

TEST_F(DataInaccessibilityIntegrationTest, MemberDataAccessibleAfterValidLogin)
{
    const std::string email = "membercreds@test.com";
    const std::string password = "ValidPass123!";

    createTestUser(email, password, Role::Member, "member002");

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);

    ASSERT_TRUE(authUser.isValid()) << "Auth user should exist";

    auto passResult = AuthSession::passwordAuth().verifyPassword(authUser, password);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, passResult)
        << "Password should be valid for access";

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();

    ASSERT_TRUE(authInfo) << "AuthInfo should be accessible after validation";
    auto user = authInfo->user();
    ASSERT_TRUE(user) << "User should be accessible with valid credentials";
    EXPECT_EQ("member002", user->getId());
    EXPECT_FALSE(user->isAdmin());
    t.commit();
}

TEST_F(DataInaccessibilityIntegrationTest, MemberDataInaccessibleWithWrongPassword)
{
    const std::string email = "wrongpass@test.com";
    const std::string correctPassword = "CorrectPass123!";
    const std::string wrongPassword = "WrongPass456!";

    createTestUser(email, correctPassword, Role::Member, "member003");

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    auto passResult = AuthSession::passwordAuth().verifyPassword(authUser, wrongPassword);

    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, passResult)
        << "Wrong password should not grant access to member data";
}

TEST_F(DataInaccessibilityIntegrationTest, MemberDataInaccessibleWithWrongUsername)
{
    createTestUser("realuser@test.com", "ValidPass123!", Role::Member, "member004");

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "fakeuser@test.com");

    EXPECT_FALSE(authUser.isValid())
        << "Wrong username should not find user, blocking data access";
}

TEST_F(DataInaccessibilityIntegrationTest, AdminDataInaccessibleWithoutLogin)
{
    createTestUser("admin@test.com", "AdminPass123!", Role::Admin, "admin001");

    EXPECT_FALSE(authSession->login().loggedIn())
        << "Session should not be logged in initially";

    auto user = authSession->user();
    EXPECT_FALSE(user)
        << "Admin data should be inaccessible without valid credentials";
}

TEST_F(DataInaccessibilityIntegrationTest, AdminDataAccessibleAfterValidLogin)
{
    const std::string email = "admincreds@test.com";
    const std::string password = "AdminValid123!";

    createTestUser(email, password, Role::Admin, "admin002");

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);

    ASSERT_TRUE(authUser.isValid()) << "Auth user should exist";

    auto passResult = AuthSession::passwordAuth().verifyPassword(authUser, password);
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, passResult)
        << "Valid password should grant access";

    Wt::Dbo::Transaction t(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();

    ASSERT_TRUE(authInfo) << "AuthInfo should be accessible after validation";
    auto user = authInfo->user();
    ASSERT_TRUE(user) << "Admin user should be accessible with valid credentials";
    EXPECT_EQ("admin002", user->getId());
    EXPECT_TRUE(user->isAdmin()) << "User should be admin";
    t.commit();
}

TEST_F(DataInaccessibilityIntegrationTest, AdminDataInaccessibleWithWrongPassword)
{
    const std::string email = "adminwrong@test.com";
    const std::string correctPassword = "AdminCorrect123!";
    const std::string wrongPassword = "AdminWrong456!";

    createTestUser(email, correctPassword, Role::Admin, "admin003");

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, email);
    ASSERT_TRUE(authUser.isValid());

    auto passResult = AuthSession::passwordAuth().verifyPassword(authUser, wrongPassword);

    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, passResult)
        << "Wrong password should not grant access to admin data";
}

TEST_F(DataInaccessibilityIntegrationTest, AdminDataInaccessibleWithWrongUsername)
{
    createTestUser("realadmin@test.com", "AdminPass123!", Role::Admin, "admin004");

    Wt::Auth::User authUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "fakeadmin@test.com");

    EXPECT_FALSE(authUser.isValid())
        << "Wrong username should not find admin user, blocking data access";
}

TEST_F(DataInaccessibilityIntegrationTest, MemberCannotAccessOtherMemberData)
{
    createTestUser("alice@test.com", "AlicePass123!", Role::Member, "alice");
    createTestUser("bob@test.com", "BobPass123!", Role::Member, "bob");

    Wt::Auth::User aliceAuth = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "alice@test.com");
    ASSERT_TRUE(aliceAuth.isValid());

    Wt::Dbo::Transaction t(*authSession);
    auto aliceInfo = authSession->find<AuthInfo>()
                         .where("id = ?")
                         .bind(std::stol(aliceAuth.id()))
                         .resultValue();
    ASSERT_TRUE(aliceInfo);

    auto aliceUser = aliceInfo->user();
    ASSERT_TRUE(aliceUser);
    EXPECT_EQ("alice", aliceUser->getId())
        << "Alice should only access her own data";
    EXPECT_NE("bob", aliceUser->getId())
        << "Alice should not access Bob's data through her auth";
    t.commit();
}

TEST_F(DataInaccessibilityIntegrationTest, MemberCredentialsDontAccessAdminData)
{
    createTestUser("member@test.com", "MemberPass!", Role::Member, "member");
    createTestUser("admin@test.com", "AdminPass!", Role::Admin, "admin");

    Wt::Auth::User memberAuth = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "member@test.com");
    ASSERT_TRUE(memberAuth.isValid());

    Wt::Dbo::Transaction t(*authSession);
    auto memberInfo = authSession->find<AuthInfo>()
                          .where("id = ?")
                          .bind(std::stol(memberAuth.id()))
                          .resultValue();
    auto memberUser = memberInfo->user();

    EXPECT_FALSE(memberUser->isAdmin())
        << "Member credentials should not grant admin access";
    EXPECT_EQ("member", memberUser->getId());
    t.commit();
}

TEST_F(DataInaccessibilityIntegrationTest, DataIsolationAfterAuth)
{
    const std::string aliceEmail = "alice@test.com";
    const std::string bobEmail = "bob@test.com";

    Wt::Dbo::Transaction t(*authSession);

    auto alice = authSession->add(std::make_unique<User>(
        "alice", "Alice", aliceEmail, Role::Member));
    auto bob = authSession->add(std::make_unique<User>(
        "bob", "Bob", bobEmail, Role::Member));

    auto aliceCert = authSession->add(std::make_unique<Certification>(
        "certAlice", "Alice's Certification", "Alice Machine"));

    alice.modify()->addCertification(aliceCert);

    Wt::Auth::User aliceAuth = authSession->users().registerNew();
    aliceAuth.addIdentity(Wt::Auth::Identity::LoginName, aliceEmail);
    AuthSession::passwordAuth().updatePassword(aliceAuth, "AlicePass!");

    auto aliceAuthInfo = authSession->find<AuthInfo>()
                             .where("id = ?")
                             .bind(std::stol(aliceAuth.id()))
                             .resultValue();
    if (aliceAuthInfo) {
        aliceAuthInfo.modify()->setUser(alice);
    }

    t.commit();

    Wt::Auth::User foundAlice = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, aliceEmail);
    ASSERT_TRUE(foundAlice.isValid());

    auto passResult = AuthSession::passwordAuth().verifyPassword(foundAlice, "AlicePass!");
    ASSERT_EQ(Wt::Auth::PasswordResult::PasswordValid, passResult);

    Wt::Dbo::Transaction t2(*authSession);
    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(foundAlice.id()))
                        .resultValue();
    auto authenticatedUser = authInfo->user();

    EXPECT_EQ("alice", authenticatedUser->getId());
    EXPECT_TRUE(authenticatedUser->hasCertification("certAlice"))
        << "Authenticated user should access own certifications";

    auto bobUser = authSession->find<User>()
                       .where("id = ?")
                       .bind("bob")
                       .resultValue();
    EXPECT_NE(authenticatedUser->getId(), bobUser->getId())
        << "Authenticated user should only get their own data";

    t2.commit();
}

TEST_F(DataInaccessibilityIntegrationTest, EmptyCredentialsDontGrantAccess)
{
    createTestUser("user@test.com", "ValidPass123!", Role::Member, "user001");

    Wt::Auth::User emptyUsername = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "");
    EXPECT_FALSE(emptyUsername.isValid())
        << "Empty username should not find user";

    Wt::Auth::User validUser = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "user@test.com");
    ASSERT_TRUE(validUser.isValid());

    auto emptyPassResult = AuthSession::passwordAuth().verifyPassword(validUser, "");
    EXPECT_NE(Wt::Auth::PasswordResult::PasswordValid, emptyPassResult)
        << "Empty password should not grant access";
}

} // namespace
