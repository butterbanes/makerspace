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
    Role roleTest = Role::Member;

    EXPECT_EQ(id, bob.id);
    EXPECT_EQ(name, bob.name);
    EXPECT_EQ(email, bob.email);
    EXPECT_EQ(roleTest, bob.role);
}

TEST(User, GetID)
{
    const User bob(id, name, email, role);
    const std::string temp = bob.id;

    bob.id = bob.getId();
    EXPECT_EQ(temp, bob.id);
}

TEST(User, GetName)
{
    const User bob(id, name, email, role);
    const std::string temp = bob.name;

    bob.name = bob.getName();
    EXPECT_EQ(temp, bob.name);
}

TEST(User, GetEmail)
{
    const User bob(id, name, email, role);
    const std::string temp = bob.email;

    bob.email = bob.getEmail();
    EXPECT_EQ(temp, bob.email);
}

TEST(User, GetCertifications)
{
    User bob(id, name, email, role);
    const std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(Certification("23", "Sewing Machine Certification",
        "Sewing Machine"));
    certifications.push_back(Certification("24", "Bulldozer Certification",
        "Bulldozer"));

    bob.certifications = certifications;
    const std::vector<std::shared_ptr<Certification>> temp = bob.certifications;

    bob.certifications = bob.getCertifications();

    EXPECT_EQ(temp, bob.certifications);
}

TEST(User, SetName)
{
    User bob(id, name, email, role);
    const std::string diffName = "Diana";

    bob.setName(diffName);
    EXPECT_EQ(diffName, bob.name);
}

TEST(User, SetEmail)
{
    User bob(id, name, email, role);
    const std::string diffEmail = "diana2@gmail.com";

    bob.setEmail(diffEmail);
    EXPECT_EQ(diffEmail, bob.email);
}

TEST(User, SetPassword)
{
    User bob(id, name, email, role);
    const std::string password = "8907!";

    bob.setPassword(password);
    EXPECT_EQ(password, bob.passwordHash);
}

TEST(User, AddCertification)
{
    User bob(id, name, email, role);
    const std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(Certification("23", "Sewing Machine Certification",
        "Sewing Machine"));

    bob.certifications = certifications;

    size_t certSizeBeforeAdd = bob.certifications.size();

    std::shared_ptr<Certification> cert2("24", "Bulldozer Certification", "Bulldozer");
    bob.addCertification(cert2);

    size_t certSizeAfterAdd = bob.certifications.size();

    EXPECT_EQ(certSizeBeforeAdd + 1, certSizeAfterAdd);
}

TEST(User, RemoveCertification)
{
    User bob(id, name, email, role);
    const std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(Certification("23", "Sewing Machine Certification",
        "Sewing Machine"));
    certifications.push_back(Certification("24", "Bulldozer Certification",
        "Bulldozer"));

    bob.certifications = certifications;

    size_t certSizeBeforeRemove = bob.certifications.size();

    bob.removeCertification("23");

    size_t certSizeAfterRemove = bob.certifications.size();

    EXPECT_EQ(certSizeBeforeRemove - 1, certSizeAfterRemove);

    std::vector<std::string> idList;
    std::string idName;
    for (size_t i = 0; i < bob.certifications.size(); i++) {
        idName = bob.certifications.at(i).getId();
        idList.push_back(idName);
    }

    EXPECT_EQ(idList.end(), std::find(idList.begin(), idList.end(), "23"));
}

TEST(User, HasCertification)
{
    User bob(id, name, email, role);
    const std::vector<std::shared_ptr<Certification>> certifications;
    certifications.push_back(Certification("23", "Sewing Machine Certification",
        "Sewing Machine"));
    certifications.push_back(Certification("24", "Bulldozer Certification",
        "Bulldozer"));

    bob.certifications = certifications;

    bool hasCert;

    /* Testing for a true case. */
    hasCert = bob.hasCertification("23");
    EXPECT_EQ(true, hasCert);

    /* Testing for a false case. */
    hasCert = bob.hasCertification("5");
    EXPECT_EQ(false, hasCert);
}

TEST(User, VerifyPassword)
{
    User bob(id, name, email, role);
    const std::string password = "12349@";

    bob.passwordHash = password;

    bool correctPassword;

    /* Testing for a true case. */
    correctPassword = bob.verifyPassword(password);
    EXPECT_EQ(true, correctPassword);

    /* Testing for a false case. */
    correctPassword = bob.verifyPassword("123");
    EXPECT_EQ(false, correctPassword);
}

} // namespace
