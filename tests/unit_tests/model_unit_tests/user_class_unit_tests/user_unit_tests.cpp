#include <gtest/gtest.h>

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

#include "../../../src/model/include/user.h"

namespace {

const std::string id = "1234";
const std::string name = "Bob Jones";
const std::string email = "bj5@gmail.com";
Role role;

TEST(User, DefaultConstructor)
{
    User bob(id, name, email, role);
    const std::string bobId = bob.getId();
    const std::string bobName = bob.getName();
    const std::string bobEmail = bob.getEmail();

    // may be good to have a getRole() method as well

    EXPECT_EQ(id, bobId);
    EXPECT_EQ(name, bobName);
    EXPECT_EQ(email, bobEmail);
}

TEST(User, GetID)
{
    const User bob(id, name, email, role);
    const std::string bobId = bob.getId();

    EXPECT_EQ(id, bobId);
}

TEST(User, GetName)
{
    const User bob(id, name, email, role);
    const std::string bobName = bob.getName();

    EXPECT_EQ(name, bobName);
}

TEST(User, GetEmail)
{
    const User bob(id, name, email, role);
    const std::string bobEmail = bob.getEmail();

    EXPECT_EQ(email, bobEmail);
}

TEST(User, GetCertifications)
{
    User bob(id, name, email, role);

    std::shared_ptr<Certification> cert1 = std::make_shared<Certification>("23",
        "Sewing Machine Certification", "Sewing Machine");

    std::shared_ptr<Certification> cert2 = std::make_shared<Certification>("24",
        "Bulldozer Certification", "Bulldozer");

    std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(cert1);
    certifications.push_back(cert2);

    bob.addCertification(cert1);
    bob.addCertification(cert2);

    const std::vector<std::shared_ptr<Certification>> bobCerts = bob.getCertifications();

    EXPECT_EQ(certifications, bobCerts);
}

TEST(User, SetName)
{
    User bob(id, name, email, role);
    const std::string diffName = "Diana";

    bob.setName(diffName);

    const std::string bobName = bob.getName();

    EXPECT_EQ(diffName, bobName);
}

TEST(User, SetEmail)
{
    User bob(id, name, email, role);
    const std::string diffEmail = "diana2@gmail.com";

    bob.setEmail(diffEmail);

    const std::string bobEmail = bob.getEmail();

    EXPECT_EQ(diffEmail, bobEmail);
}

// need getPassword() method to test setPassword()
/*
TEST(User, SetPassword)
{
    User bob(id, name, email, role);
    const std::string password = "8907!";

    bob.setPassword(password);

        const std::string bobPassword = bob.getPassword();

    EXPECT_EQ(password, bobPassword);
}
*/

TEST(User, AddCertification)
{
    User bob(id, name, email, role);

    std::shared_ptr<Certification> cert1 = std::make_shared<Certification>("23",
        "Sewing Machine Certification", "Sewing Machine");

    std::shared_ptr<Certification> cert2 = std::make_shared<Certification>("24",
        "Bulldozer Certification", "Bulldozer");

    bob.addCertification(cert1);
    bob.addCertification(cert2);

    std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(cert1);
    certifications.push_back(cert2);

    const std::vector<std::shared_ptr<Certification>> bobCerts = bob.getCertifications();

    EXPECT_EQ(certifications, bobCerts);
}

// issues in removeCertification() logic; will uncomment once resolved
/*
TEST(User, RemoveCertification)
{
    User bob(id, name, email, role);

        std::shared_ptr<Certification> cert1 = std::make_shared<Certification>("23",
                "Sewing Machine Certification", "Sewing Machine");

        std::shared_ptr<Certification> cert2 = std::make_shared<Certification>("24",
                "Bulldozer Certification", "Bulldozer");

    std::vector<std::shared_ptr<Certification>> certifications;
        certifications.push_back(cert2);

    bob.addCertification(cert1);
        bob.addCertification(cert2);

    bob.removeCertification("23");

        const std::vector<std::shared_ptr<Certification>> bobCerts = bob.getCertifications();

    EXPECT_EQ(certifications, bobCerts);
}
*/

// issues in hasCertification() logic; will uncomment once resolved
/*
TEST(User, HasCertification)
{
    User bob(id, name, email, role);

        std::shared_ptr<Certification> cert1 = std::make_shared<Certification>("23",
                "Sewing Machine Certification", "Sewing Machine");

        std::shared_ptr<Certification> cert2 = std::make_shared<Certification>("24",
                "Bulldozer Certification", "Bulldozer");

        bob.addCertification(cert1);
        bob.addCertification(cert2);

    bool hasCert;

    // Testing for a true case.
    hasCert = bob.hasCertification("23");
    EXPECT_EQ(true, hasCert);

    // Testing for a false case.
    hasCert = bob.hasCertification("5");
    EXPECT_EQ(false, hasCert);
}
*/

// need getPassword() method to test verifyPassword()
/*
TEST(User, VerifyPassword)
{
    User bob(id, name, email, role);
    const std::string password = "12349@";

    bob.setPassword(password);

    bool correctPassword;

        const std::string bobPassword = bob.getPassword();

    // Testing for a true case.
    correctPassword = bob.verifyPassword(bobPassword);
    EXPECT_EQ(true, correctPassword);

    // Testing for a false case.
    correctPassword = bob.verifyPassword("123");
    EXPECT_EQ(false, correctPassword);
}
*/

} // namespace
