#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>

#include "../../../../src/model/include/admin.h"
#include "../../../../src/model/include/certification.h"
#include "../../../../src/model/include/database.h"
#include "../../../../src/model/include/user.h"

namespace {

class AdminTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        database = std::make_unique<Database>(":memory:");

        database->createTables();
    }

    void TearDown() override
    {
        database.reset();
    }

    std::unique_ptr<Database> database;
    const std::string adminId = "admin123";
    const std::string adminName = "Gandalf";
    const std::string adminEmail = "gandalf@middleearth.com";
    Role adminRole = Role::Admin;
};

TEST_F(AdminTest, ParameterizedConstructor)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    EXPECT_EQ(adminId, admin.getId());
    EXPECT_EQ(adminName, admin.getName());
    EXPECT_EQ(adminEmail, admin.getEmail());
    EXPECT_TRUE(admin.isAdmin());
}

TEST_F(AdminTest, InheritsFromUser)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    EXPECT_EQ(adminId, admin.getId());
    EXPECT_EQ(adminName, admin.getName());
    EXPECT_EQ(adminEmail, admin.getEmail());
}

TEST_F(AdminTest, AdminRoleIsCorrect)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    EXPECT_TRUE(admin.isAdmin());
}

TEST_F(AdminTest, AssignCertification)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>("user123", "Samwise", "sam@shire.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>("cert001", "3D Printer Certification", "3D Printer"));

    EXPECT_TRUE(user->getCertifications().empty());

    admin.assignCertification(*user.modify(), cert);

    const auto& userCerts = user->getCertifications();
    EXPECT_EQ(1U, userCerts.size());
    EXPECT_EQ(cert, *userCerts.begin());
    EXPECT_TRUE(user->hasCertification("cert001"));

    t.commit();
}

TEST_F(AdminTest, RemoveCertification)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>("user456", "Merry", "merry@shire.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>("cert001", "Laser Cutter Certification", "Laser Cutter"));
    auto cert2 = database->session().add(std::make_unique<Certification>("cert002", "Soldering Certification", "Soldering Iron"));

    admin.assignCertification(*user.modify(), cert1);
    admin.assignCertification(*user.modify(), cert2);

    EXPECT_EQ(2U, user->getCertifications().size());
    EXPECT_TRUE(user->hasCertification("cert001"));
    EXPECT_TRUE(user->hasCertification("cert002"));

    admin.removeCertification(*user.modify(), "cert002");

    const auto& userCerts = user->getCertifications();
    EXPECT_EQ(1U, userCerts.size());
    EXPECT_EQ(cert1, *userCerts.begin());
    EXPECT_TRUE(user->hasCertification("cert001"));
    EXPECT_FALSE(user->hasCertification("cert002"));

    t.commit();
}

TEST_F(AdminTest, ListAllUsers)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto user1 = database->session().add(std::make_unique<User>("user1", "Samwise", "sam@shire.com", Role::Member));
    auto user2 = database->session().add(std::make_unique<User>("user2", "Frodo", "frodo@shire.com", Role::Member));
    auto user3 = database->session().add(std::make_unique<User>("user3", "Pippin", "pippin@shire.com", Role::Member));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allUsers = admin.listAllUsers();
    EXPECT_EQ(3U, allUsers.size());
    t2.commit();
}

TEST_F(AdminTest, ListAllCertifications)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto cert1 = database->session().add(std::make_unique<Certification>("cert1", "3D Printer", "Ultimaker 3"));
    auto cert2 = database->session().add(std::make_unique<Certification>("cert2", "Laser Cutter", "Epilog Laser"));
    auto cert3 = database->session().add(std::make_unique<Certification>("cert3", "CNC Router", "ShopBot"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allCerts = admin.listAllCertifications();
    EXPECT_EQ(3U, allCerts.size());
    t2.commit();
}

TEST_F(AdminTest, FindUserById)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>("findme", "Aragorn", "aragorn@gondor.com", Role::Member));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto foundUser = admin.findUserById("findme");
    EXPECT_TRUE(foundUser);
    EXPECT_EQ("findme", foundUser->getId());
    EXPECT_EQ("Aragorn", foundUser->getName());

    auto notFound = admin.findUserById("nonexistent");
    EXPECT_FALSE(notFound);
    t2.commit();
}

TEST_F(AdminTest, FindCertificationById)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>("findcert", "Wood Lathe", "Jet Lathe"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto foundCert = admin.findCertificationById("findcert");
    EXPECT_TRUE(foundCert);
    EXPECT_EQ("findcert", foundCert->getId());
    EXPECT_EQ("Wood Lathe", foundCert->getName());

    auto notFound = admin.findCertificationById("nonexistent");
    EXPECT_FALSE(notFound);
    t2.commit();
}

TEST_F(AdminTest, SearchUsers)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    Wt::Dbo::Transaction t(database->session());

    auto user1 = database->session().add(std::make_unique<User>("user1", "Gimli", "gimli@erebor.com", Role::Member));
    auto user2 = database->session().add(std::make_unique<User>("user2", "Legolas", "legolas@mirkwood.com", Role::Member));
    auto user3 = database->session().add(std::make_unique<User>("user3", "Gandalf", "gandalf@middleearth.com", Role::Admin));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto searchResults = admin.searchUsers("Gimli");
    EXPECT_EQ(1U, searchResults.size());
    EXPECT_EQ("Gimli", (*searchResults.begin())->getName());

    auto emailResults = admin.searchUsers("legolas");
    EXPECT_EQ(1U, emailResults.size());
    EXPECT_EQ("Legolas", (*emailResults.begin())->getName());

    auto multiResults = admin.searchUsers("g");
    EXPECT_GE(multiResults.size(), 1U);
    t2.commit();
}

TEST_F(AdminTest, CreateUser)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    auto newUser = admin.createUser("Boromir", "boromir@gondor.com", Role::Member);
    EXPECT_TRUE(newUser);
    EXPECT_EQ("Boromir", newUser->getName());
    EXPECT_EQ("boromir@gondor.com", newUser->getEmail());
    EXPECT_FALSE(newUser->isAdmin());

    Wt::Dbo::Transaction t(database->session());
    auto foundUser = admin.findUserById(newUser->getId());
    EXPECT_TRUE(foundUser);
    EXPECT_EQ(newUser->getId(), foundUser->getId());
    t.commit();
}

TEST_F(AdminTest, CreateCertification)
{
    Admin admin(adminId, adminName, adminEmail, adminRole, *database);

    auto newCert = admin.createCertification("Milling Machine", "Bridgeport Mill");
    EXPECT_TRUE(newCert);
    EXPECT_EQ("Milling Machine", newCert->getName());
    EXPECT_EQ("Bridgeport Mill", newCert->getMachineName());

    Wt::Dbo::Transaction t(database->session());
    auto foundCert = admin.findCertificationById(newCert->getId());
    EXPECT_TRUE(foundCert);
    EXPECT_EQ(newCert->getId(), foundCert->getId());
    t.commit();
}

} // namespace
