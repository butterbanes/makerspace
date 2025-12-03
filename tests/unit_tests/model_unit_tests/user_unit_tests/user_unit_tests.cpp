#include <gtest/gtest.h>

#include "user.h"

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

TEST_F(UserTest, CertificationManagement)
{
    User user(userId, userName, userEmail, memberRole);

    auto cert1 = std::make_shared<Certification>("cert001", "3D Printer Certification", "3D Printer");
    auto cert2 = std::make_shared<Certification>("cert002", "Laser Cutter Certification", "Laser Cutter");

    EXPECT_TRUE(user.getCertifications().empty());
    EXPECT_FALSE(user.hasCertification("cert001"));

    user.addCertification(cert1);
    EXPECT_EQ(1, user.getCertifications().size());
    EXPECT_TRUE(user.hasCertification("cert001"));

    user.addCertification(cert2);
    EXPECT_EQ(2, user.getCertifications().size());
    EXPECT_TRUE(user.hasCertification("cert001"));
    EXPECT_TRUE(user.hasCertification("cert002"));

    user.removeCertification("cert001");
    EXPECT_EQ(1, user.getCertifications().size());
    EXPECT_FALSE(user.hasCertification("cert001"));
    EXPECT_TRUE(user.hasCertification("cert002"));
}

TEST_F(UserTest, VerifyPassword)
{
    User user(userId, userName, userEmail, memberRole);
    const std::string password = "securePass123!";

    user.setPassword(password);

    EXPECT_TRUE(user.verifyPassword(password));
    EXPECT_FALSE(user.verifyPassword("wrongPassword"));
}

} // namespace
