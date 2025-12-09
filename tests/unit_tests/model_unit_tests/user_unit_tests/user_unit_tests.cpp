#include <gtest/gtest.h>

#include "../../../../src/model/include/certification.h"
#include "../../../../src/model/include/database.h"
#include "../../../../src/model/include/user.h"

#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <Wt/Dbo/ptr.h>

namespace {

class UserTest : public ::testing::Test {
protected:
    void SetUp() override
    {
    }

    const std::string userId = "user123";
    const std::string userName = "Alice Smith";
    const std::string userEmail = "alice@example.com";
    Role memberRole = Role::Member;
    Role adminRole = Role::Admin;
};

TEST_F(UserTest, ParameterizedConstructor)
{
    User user(userId, userName, userEmail, memberRole);

    EXPECT_EQ(userId, user.getId());
    EXPECT_EQ(userName, user.getName());
    EXPECT_EQ(userEmail, user.getEmail());
    EXPECT_FALSE(user.isAdmin());
}

TEST_F(UserTest, DefaultConstructor)
{
    User user;
    EXPECT_EQ("", user.getId());
    EXPECT_EQ("", user.getName());
    EXPECT_EQ("", user.getEmail());
}

TEST_F(UserTest, GettersWork)
{
    User user(userId, userName, userEmail, memberRole);

    EXPECT_EQ(userId, user.getId());
    EXPECT_EQ(userName, user.getName());
    EXPECT_EQ(userEmail, user.getEmail());
}

TEST_F(UserTest, AdminRoleRecognition)
{
    User memberUser(userId, userName, userEmail, memberRole);
    User adminUser("admin456", "Admin User", "admin@example.com", adminRole);

    EXPECT_FALSE(memberUser.isAdmin());
    EXPECT_TRUE(adminUser.isAdmin());
}

TEST_F(UserTest, PasswordManagement)
{
    User user(userId, userName, userEmail, memberRole);
    const std::string password = "securePassword123!";

    user.setPassword(password);
    EXPECT_EQ(password, user.getPassword());
}

TEST_F(UserTest, SettersWork)
{
    User user(userId, userName, userEmail, memberRole);

    const std::string newName = "Updated Name";
    const std::string newEmail = "updated@example.com";
    const std::string newPassword = "newPassword456!";

    user.setName(newName);
    user.setEmail(newEmail);
    user.setPassword(newPassword);

    EXPECT_EQ(newName, user.getName());
    EXPECT_EQ(newEmail, user.getEmail());
    EXPECT_EQ(newPassword, user.getPassword());
}

TEST_F(UserTest, EdgeCaseHandling)
{
    User user("", "", "", memberRole);

    EXPECT_EQ("", user.getId());
    EXPECT_EQ("", user.getName());
    EXPECT_EQ("", user.getEmail());

    user.setName("Valid Name");
    user.setEmail("valid@example.com");
    user.setPassword("password123");

    EXPECT_EQ("Valid Name", user.getName());
    EXPECT_EQ("valid@example.com", user.getEmail());
    EXPECT_EQ("password123", user.getPassword());
}

TEST_F(UserTest, LongStrings)
{
    const std::string longId = std::string(100, 'a');
    const std::string longName = std::string(200, 'b');
    const std::string longEmail = std::string(150, 'c') + "@example.com";

    User user(longId, longName, longEmail, memberRole);

    EXPECT_EQ(longId, user.getId());
    EXPECT_EQ(longName, user.getName());
    EXPECT_EQ(longEmail, user.getEmail());
}

TEST_F(UserTest, SpecialCharacters)
{
    const std::string specialId = "user-123_@#$%";
    const std::string specialName = "User & Name (Advanced)";
    const std::string specialEmail = "user+test@example.com";

    User user(specialId, specialName, specialEmail, memberRole);

    EXPECT_EQ(specialId, user.getId());
    EXPECT_EQ(specialName, user.getName());
    EXPECT_EQ(specialEmail, user.getEmail());
}

TEST_F(UserTest, SetNameMultipleTimes)
{
    User user(userId, userName, userEmail, memberRole);

    user.setName("First Name");
    EXPECT_EQ("First Name", user.getName());

    user.setName("Second Name");
    EXPECT_EQ("Second Name", user.getName());

    user.setName("Third Name");
    EXPECT_EQ("Third Name", user.getName());
}

TEST_F(UserTest, SetEmailMultipleTimes)
{
    User user(userId, userName, userEmail, memberRole);

    user.setEmail("first@example.com");
    EXPECT_EQ("first@example.com", user.getEmail());

    user.setEmail("second@example.com");
    EXPECT_EQ("second@example.com", user.getEmail());

    user.setEmail("third@example.com");
    EXPECT_EQ("third@example.com", user.getEmail());
}

TEST_F(UserTest, SetPasswordMultipleTimes)
{
    User user(userId, userName, userEmail, memberRole);

    user.setPassword("password1");
    EXPECT_EQ("password1", user.getPassword());
    EXPECT_TRUE(user.verifyPassword("password1"));

    user.setPassword("password2");
    EXPECT_EQ("password2", user.getPassword());
    EXPECT_TRUE(user.verifyPassword("password2"));
    EXPECT_FALSE(user.verifyPassword("password1"));
}

TEST_F(UserTest, UnicodeCharacters)
{
    const std::string unicodeId = "user-测试-123";
    const std::string unicodeName = "José García";
    const std::string unicodeEmail = "josé@example.com";

    User user(unicodeId, unicodeName, unicodeEmail, memberRole);

    EXPECT_EQ(unicodeId, user.getId());
    EXPECT_EQ(unicodeName, user.getName());
    EXPECT_EQ(unicodeEmail, user.getEmail());
}

TEST_F(UserTest, VerifyPassword)
{
    User user(userId, userName, userEmail, memberRole);
    const std::string password = "securePass123!";

    user.setPassword(password);

    EXPECT_TRUE(user.verifyPassword(password));
    EXPECT_FALSE(user.verifyPassword("wrongPassword"));
}

class UserDatabaseTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        database = std::make_unique<Database>(":memory:");

        database->session().mapClass<User>("users");
        database->session().mapClass<Certification>("certifications");
        database->session().mapClass<AuthInfo>("auth_info");
        database->session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
        database->session().mapClass<AuthInfo::AuthTokenType>("auth_token");

        database->session().createTables();
    }

    void TearDown() override
    {
        database.reset();
    }

    std::unique_ptr<Database> database;
};

TEST_F(UserDatabaseTest, PersistAndLoad)
{
    const std::string userId = "user001";
    const std::string userName = "Test User";
    const std::string userEmail = "test@example.com";
    Role role = Role::Member;

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(userId, userName, userEmail, role));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto loadedUser = database->session().find<User>().where("id = ?").bind(userId).resultValue();

    ASSERT_TRUE(loadedUser);
    EXPECT_EQ(userId, loadedUser->getId());
    EXPECT_EQ(userName, loadedUser->getName());
    EXPECT_EQ(userEmail, loadedUser->getEmail());
    EXPECT_FALSE(loadedUser->isAdmin());
    t2.commit();
}

TEST_F(UserDatabaseTest, UpdateFields)
{
    const std::string userId = "user002";
    const std::string originalName = "Original Name";
    const std::string originalEmail = "original@example.com";
    const std::string updatedName = "Updated Name";
    const std::string updatedEmail = "updated@example.com";

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(userId, originalName, originalEmail, Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto userToUpdate = database->session().find<User>().where("id = ?").bind(userId).resultValue();
    ASSERT_TRUE(userToUpdate);

    userToUpdate.modify()->setName(updatedName);
    userToUpdate.modify()->setEmail(updatedEmail);
    t2.commit();

    Wt::Dbo::Transaction t3(database->session());
    auto updatedUser = database->session().find<User>().where("id = ?").bind(userId).resultValue();
    ASSERT_TRUE(updatedUser);
    EXPECT_EQ(userId, updatedUser->getId());
    EXPECT_EQ(updatedName, updatedUser->getName());
    EXPECT_EQ(updatedEmail, updatedUser->getEmail());
    t3.commit();
}

TEST_F(UserDatabaseTest, AdminRolePersistence)
{
    const std::string userId = "admin001";
    const std::string userName = "Admin User";
    const std::string userEmail = "admin@example.com";

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(userId, userName, userEmail, Role::Admin));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto loadedUser = database->session().find<User>().where("id = ?").bind(userId).resultValue();
    ASSERT_TRUE(loadedUser);
    EXPECT_TRUE(loadedUser->isAdmin());
    t2.commit();
}

TEST_F(UserDatabaseTest, UserCertificationRelationship)
{
    const std::string userId = "user003";
    const std::string certId = "cert001";

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(userId, "Test User", "test@example.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(certId, "Test Cert", "Test Machine"));

    user.modify()->addCertification(cert);
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto loadedUser = database->session().find<User>().where("id = ?").bind(userId).resultValue();
    ASSERT_TRUE(loadedUser);

    const auto& certs = loadedUser->getCertifications();
    EXPECT_EQ(1U, certs.size());
    EXPECT_TRUE(loadedUser->hasCertification(certId));
    t2.commit();
}

TEST_F(UserDatabaseTest, RemoveCertificationFromUser)
{
    const std::string userId = "user004";
    const std::string certId1 = "cert001";
    const std::string certId2 = "cert002";

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(userId, "Test User", "test@example.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(certId1, "Cert 1", "Machine 1"));
    auto cert2 = database->session().add(std::make_unique<Certification>(certId2, "Cert 2", "Machine 2"));

    user.modify()->addCertification(cert1);
    user.modify()->addCertification(cert2);
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto userToUpdate = database->session().find<User>().where("id = ?").bind(userId).resultValue();
    ASSERT_TRUE(userToUpdate);
    userToUpdate.modify()->removeCertification(certId1);
    t2.commit();

    Wt::Dbo::Transaction t3(database->session());
    auto loadedUser = database->session().find<User>().where("id = ?").bind(userId).resultValue();
    ASSERT_TRUE(loadedUser);
    EXPECT_EQ(1U, loadedUser->getCertifications().size());
    EXPECT_FALSE(loadedUser->hasCertification(certId1));
    EXPECT_TRUE(loadedUser->hasCertification(certId2));
    t3.commit();
}

TEST_F(UserDatabaseTest, FindNonExistent)
{
    Wt::Dbo::Transaction t(database->session());
    auto user = database->session().find<User>().where("id = ?").bind("non-existent").resultValue();
    EXPECT_FALSE(user);
    t.commit();
}

TEST_F(UserDatabaseTest, MultipleUsers)
{
    Wt::Dbo::Transaction t(database->session());

    database->session().add(std::make_unique<User>("user1", "User One", "user1@example.com", Role::Member));
    database->session().add(std::make_unique<User>("user2", "User Two", "user2@example.com", Role::Member));
    database->session().add(std::make_unique<User>("user3", "User Three", "user3@example.com", Role::Admin));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allUsers = database->session().find<User>();
    size_t count = 0;
    for (const auto& user : allUsers.resultList()) {
        count++;
        EXPECT_TRUE(user->getId() == "user1" || user->getId() == "user2" || user->getId() == "user3");
    }
    EXPECT_EQ(3U, count);
    t2.commit();
}

} // namespace
