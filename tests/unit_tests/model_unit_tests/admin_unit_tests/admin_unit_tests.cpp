#include <Wt/Dbo/Session.h>
#include <gtest/gtest.h>

#include "admin.h"

namespace {

class AdminTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        // Create a basic session for testing
        // Note: For more comprehensive testing, you'd set up a real database backend
        session = std::make_unique<Wt::Dbo::Session>();
    }

    void TearDown() override
    {
        session.reset();
    }

    std::unique_ptr<Wt::Dbo::Session> session;
    const std::string adminId = "admin123";
    const std::string adminName = "Gandalf";
    const std::string adminEmail = "gandalf@middleearth.com";
    Role adminRole = Role::Admin;
};

TEST_F(AdminTest, ParameterizedConstructor)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *session);

    EXPECT_EQ(adminId, admin.getId());
    EXPECT_EQ(adminName, admin.getName());
    EXPECT_EQ(adminEmail, admin.getEmail());
    EXPECT_TRUE(admin.isAdmin());
}

TEST_F(AdminTest, InheritsFromUser)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *session);

    // Test that Admin inherits User functionality
    EXPECT_EQ(adminId, admin.getId());
    EXPECT_EQ(adminName, admin.getName());
    EXPECT_EQ(adminEmail, admin.getEmail());
}

TEST_F(AdminTest, AdminRoleIsCorrect)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *session);

    // Admin should always have admin privileges
    EXPECT_TRUE(admin.isAdmin());
}

TEST_F(AdminTest, AssignCertification)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *session);

    const std::string userId = "user123";
    const std::string userName = "Samwise";
    const std::string userEmail = "sam@shire.com";
    Role memberRole = Role::Member;
    User user(userId, userName, userEmail, memberRole);

    auto cert = std::make_shared<Certification>("cert001", "3D Printer Certification", "3D Printer");

    // Initially user should have no certifications
    EXPECT_TRUE(user.getCertifications().empty());

    admin.assignCertification(user, cert);

    // User should now have the certification
    const auto& userCerts = user.getCertifications();
    EXPECT_EQ(1, userCerts.size());
    EXPECT_EQ(cert, userCerts[0]);
    EXPECT_TRUE(user.hasCertification("cert001"));
}

TEST_F(AdminTest, RemoveCertification)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *session);

    const std::string userId = "user456";
    const std::string userName = "Merry";
    const std::string userEmail = "merry@shire.com";
    Role memberRole = Role::Member;
    User user(userId, userName, userEmail, memberRole);

    auto cert1 = std::make_shared<Certification>("cert001", "Laser Cutter Certification", "Laser Cutter");
    auto cert2 = std::make_shared<Certification>("cert002", "Soldering Certification", "Soldering Iron");

    // Add certifications
    admin.assignCertification(user, cert1);
    admin.assignCertification(user, cert2);

    EXPECT_EQ(2, user.getCertifications().size());
    EXPECT_TRUE(user.hasCertification("cert001"));
    EXPECT_TRUE(user.hasCertification("cert002"));

    // Remove one certification
    admin.removeCertification(user, "cert002");

    const auto& userCerts = user.getCertifications();
    EXPECT_EQ(1, userCerts.size());
    EXPECT_EQ(cert1, userCerts[0]);
    EXPECT_TRUE(user.hasCertification("cert001"));
    EXPECT_FALSE(user.hasCertification("cert002"));
}

/*
 * If the functionality is to list all the users, it currently is only
 * returning the vector of all the users. If this is the intended functionality,
 * then the method name should be changed to getAllUsers() for clarity. If the
 * intended functionality is to both list the users and return them, then the
 * method should also include listing users in the users vector.
 */
/*
TEST(Admin, ListAllUsers)
{
        // Cannot test yet due to unclear implementation.
}
*/

/*
 * If the functionality is to list all the certs, it currently is only
 * returning the vector of all the certs. If this is the intended functionality,
 * then the method name should be changed to getAllCertifications() for clarity. If the
 * intended functionality is to both list the certs and return them, then the
 * method should also include listing certs in the certs vector.
 */
/*
TEST(Admin, ListAllCertifications)
{
        // Cannot test yet due to unclear implementation.
}
*/

// Cannot run test unitl generateUID() is implemented
/*
TEST(Admin, FindUserByID)
{
        Admin admin(id, name, email, role);

        admin.createUser("Samwise", "SamwisePotatoes@yahoo.com", role);
        admin.createUser("Legolas", "LegolasTheArcher@gmail.com", role);

        const std::string findId = "1289";
        const std::shared_ptr<User> foundUser = admin.findUserById(findId);

        // assuming listAllUsers() still returns users vector
        const std::vector<std::shared_ptr<User>> allUsers = admin.listAllUsers();

        // assuming user Samwise is the one with user ID = 1289
        EXPECT_EQ(allUsers.at(0), foundUser);
}
*/

// Cannot run test until generateCID() is implemented
/*
TEST(Admin, FindCertificationByID)
{
        Admin admin(id, name, email, role);

        admin.createCertification("Potato Peeler Certification", "Potato Peeler");
        admin.createCertification("Gardening Hose Certification", "Gardening Hose");

        const std::string findId = "15";
        const std::shared_ptr<Certification> foundCert = admin.findCertificationById(findId);

        // assuming listAllCertifications() still returns certifications vector
        const std::vector<std::shared_ptr<Certification>> allCerts = admin.listAllCertifications();

        // assuming Potato Peeler cert is the one with cert ID = 15
        EXPECT_EQ(allCerts.at(0), foundCert);
}
*/

// no implementation yet
/*
TEST(Admin, SearchUsers)
{

}
*/

/*
 * I don't believe createUser() should return anything; it should just add the
 * new user to the user vector.
 */
/*
TEST(Admin, CreateUser)
{
        // Cannot test yet due to unclear implementation and no generateUID() imp.
}
*/

/*
 * I don't believe createCertification() should return anything; it should just
 * add the new cert to the certification vector.
 */
/*
TEST(Admin, CreateCertification)
{
        // Cannot test yet due to unclear implementation and no generateCID() imp.
}
*/

} // namespace
