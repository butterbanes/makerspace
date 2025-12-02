#include <gtest/gtest.h>

#include "../../../src/model/include/admin.h"

namespace {

const std::string id = "1234";
const std::string name = "Frodo";
const std::string email = "frodoLOTR@gmail.com";
Role role;

TEST(Admin, ParameterizedConstructor)
{
    const Admin admin(id, name, email, role);
    const std::string adminId = admin.getId();
    const std::string adminName = admin.getName();
    const std::string adminEmail = admin.getEmail();
    bool isAdmin = admin.isAdmin();

    EXPECT_EQ(id, adminId);
    EXPECT_EQ(name, adminName);
    EXPECT_EQ(email, adminEmail);
    EXPECT_EQ(true, isAdmin);
}

TEST(Admin, AssignCertification)
{
    Admin admin(id, name, email, role);

    const std::string samwiseId = "1235";
    const std::string samwiseName = "Samwise";
    const std::string samwiseEmail = "SamwisePotatoes@yahoo.com";
    User samwise(samwiseId, samwiseName, samwiseEmail, role);

    std::shared_ptr<Certification> cert1 = std::make_shared<Certification>("15",
        "Potato Peeler Certification", "Potato Peeler");

    admin.assignCertification(samwise, cert1);

    const std::vector<std::shared_ptr<Certification>> samwiseCerts = samwise.getCertifications();

    std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(cert1);

    EXPECT_EQ(certifications, samwiseCerts);
}

TEST(Admin, RemoveCertification)
{
    Admin admin(id, name, email, role);

    const std::string samwiseId = "1235";
    const std::string samwiseName = "Samwise";
    const std::string samwiseEmail = "SamwisePotatoes@yahoo.com";
    User samwise(samwiseId, samwiseName, samwiseEmail, role);

    std::shared_ptr<Certification> cert1 = std::make_shared<Certification>("15",
        "Potato Peeler Certification", "Potato Peeler");
    std::shared_ptr<Certification> cert2 = std::make_shared<Certification>("16",
        "Gardening Hose Certification", "Gardening Hose");

    admin.assignCertification(samwise, cert1);
    admin.assignCertification(samwise, cert2);

    admin.removeCertification(samwise, cert2->getId());

    const std::vector<std::shared_ptr<Certification>> samwiseCerts = samwise.getCertifications();

    std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(cert1);

    EXPECT_EQ(certifications, samwiseCerts);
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
