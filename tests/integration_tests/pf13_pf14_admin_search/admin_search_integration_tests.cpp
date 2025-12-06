#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>
#include <set>

#include "admin.h"
#include "certification.h"
#include "database.h"
#include "enumRole.h"
#include "user.h"

namespace {

class AdminSearchIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        database = std::make_unique<Database>(":memory:");
        database->createTables();

        adminRole = Role::Admin;
        admin = std::make_unique<Admin>(
            "admin001", "Test Admin", "admin@test.com", adminRole, *database);

        setupTestData();
    }

    void TearDown() override
    {
        admin.reset();
        database.reset();
    }

    void setupTestData()
    {
        Wt::Dbo::Transaction t(database->session());

        cert3DPrinter = database->session().add(std::make_unique<Certification>(
            "cert3d", "3D Printer Certification", "Ultimaker 3"));
        certLaser = database->session().add(std::make_unique<Certification>(
            "certLaser", "Laser Cutter Certification", "Epilog Helix"));
        certCNC = database->session().add(std::make_unique<Certification>(
            "certCNC", "CNC Router Certification", "ShopBot PRSalpha"));
        certMill = database->session().add(std::make_unique<Certification>(
            "certMill", "Milling Machine Certification", "Bridgeport Mill"));

        userAlice = database->session().add(std::make_unique<User>(
            "alice", "Alice Johnson", "alice@test.com", Role::Member));
        userBob = database->session().add(std::make_unique<User>(
            "bob", "Bob Smith", "bob@test.com", Role::Member));
        userCarl = database->session().add(std::make_unique<User>(
            "carl", "Carl Williams", "carl@test.com", Role::Member));
        userDiana = database->session().add(std::make_unique<User>(
            "diana", "Diana Miller", "diana@test.com", Role::Member));

        userAlice.modify()->addCertification(cert3DPrinter);
        userAlice.modify()->addCertification(certLaser);

        userBob.modify()->addCertification(cert3DPrinter);
        userBob.modify()->addCertification(certCNC);

        userCarl.modify()->addCertification(certLaser);
        userCarl.modify()->addCertification(certCNC);
        userCarl.modify()->addCertification(certMill);

        userDiana.modify()->addCertification(cert3DPrinter);

        t.commit();
    }

    std::unique_ptr<Database> database;
    std::unique_ptr<Admin> admin;
    Role adminRole;

    Wt::Dbo::ptr<Certification> cert3DPrinter;
    Wt::Dbo::ptr<Certification> certLaser;
    Wt::Dbo::ptr<Certification> certCNC;
    Wt::Dbo::ptr<Certification> certMill;

    Wt::Dbo::ptr<User> userAlice;
    Wt::Dbo::ptr<User> userBob;
    Wt::Dbo::ptr<User> userCarl;
    Wt::Dbo::ptr<User> userDiana;
};

TEST_F(AdminSearchIntegrationTest, AdminCanListAllCertifications)
{
    Wt::Dbo::Transaction t(database->session());

    auto allCerts = admin->listAllCertifications();

    EXPECT_EQ(4U, allCerts.size()) << "Admin should be able to list all certifications";
    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanFindCertificationById)
{
    Wt::Dbo::Transaction t(database->session());

    auto found = admin->findCertificationById("cert3d");

    ASSERT_TRUE(found) << "Admin should find certification by ID";
    EXPECT_EQ("3D Printer Certification", found->getName());
    EXPECT_EQ("Ultimaker 3", found->getMachineName());
    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanViewCertificationName)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = admin->findCertificationById("certLaser");

    ASSERT_TRUE(cert);
    EXPECT_EQ("Laser Cutter Certification", cert->getName())
        << "Admin should be able to view certification name";
    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanViewMembersWithCertification)
{
    Wt::Dbo::Transaction t(database->session());

    std::vector<std::string> certifiedMembers;
    auto allUsers = admin->listAllUsers();

    for (auto& user : allUsers) {
        if (user->hasCertification("cert3d")) {
            certifiedMembers.push_back(user->getName());
        }
    }

    EXPECT_EQ(3U, certifiedMembers.size())
        << "Admin should see list of members with certification";

    std::set<std::string> expectedMembers = { "Alice Johnson", "Bob Smith", "Diana Miller" };
    for (const auto& member : certifiedMembers) {
        EXPECT_TRUE(expectedMembers.count(member) > 0)
            << "Member '" << member << "' should be in expected list";
    }

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanViewMembersForEachCertification)
{
    Wt::Dbo::Transaction t(database->session());

    std::vector<Wt::Dbo::ptr<User>> allUsers = { userAlice, userBob, userCarl, userDiana };

    int laserCertCount = 0;
    for (auto& user : allUsers) {
        if (user->hasCertification("certLaser")) {
            laserCertCount++;
        }
    }
    EXPECT_EQ(2, laserCertCount) << "2 members should have Laser Cutter certification";

    int cncCertCount = 0;
    for (auto& user : allUsers) {
        if (user->hasCertification("certCNC")) {
            cncCertCount++;
        }
    }
    EXPECT_EQ(2, cncCertCount) << "2 members should have CNC certification";

    int millCertCount = 0;
    for (auto& user : allUsers) {
        if (user->hasCertification("certMill")) {
            millCertCount++;
        }
    }
    EXPECT_EQ(1, millCertCount) << "1 member should have Mill certification";

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanSearchCertificationsByName)
{
    Wt::Dbo::Transaction t(database->session());

    auto allCerts = admin->listAllCertifications();

    std::vector<Wt::Dbo::ptr<Certification>> laserCerts;
    for (auto& cert : allCerts) {
        if (cert->getName().find("Laser") != std::string::npos) {
            laserCerts.push_back(cert);
        }
    }

    EXPECT_EQ(1U, laserCerts.size()) << "Should find 1 certification with 'Laser'";
    EXPECT_EQ("Laser Cutter Certification", laserCerts[0]->getName());

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanListAllEquipment)
{
    Wt::Dbo::Transaction t(database->session());

    auto allCerts = admin->listAllCertifications();

    std::set<std::string> equipmentNames;
    for (auto& cert : allCerts) {
        equipmentNames.insert(cert->getMachineName());
    }

    EXPECT_EQ(4U, equipmentNames.size()) << "Admin should be able to list all equipment";

    EXPECT_TRUE(equipmentNames.count("Ultimaker 3") > 0);
    EXPECT_TRUE(equipmentNames.count("Epilog Helix") > 0);
    EXPECT_TRUE(equipmentNames.count("ShopBot PRSalpha") > 0);
    EXPECT_TRUE(equipmentNames.count("Bridgeport Mill") > 0);

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanFindEquipmentByName)
{
    Wt::Dbo::Transaction t(database->session());

    auto allCerts = admin->listAllCertifications();

    Wt::Dbo::ptr<Certification> foundEquipment;
    for (auto& cert : allCerts) {
        if (cert->getMachineName() == "Epilog Helix") {
            foundEquipment = cert;
            break;
        }
    }

    ASSERT_TRUE(foundEquipment) << "Admin should find equipment by name";
    EXPECT_EQ("Epilog Helix", foundEquipment->getMachineName());
    EXPECT_EQ("Laser Cutter Certification", foundEquipment->getName());

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanViewSpecificEquipmentName)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = admin->findCertificationById("certCNC");

    ASSERT_TRUE(cert);
    EXPECT_EQ("ShopBot PRSalpha", cert->getMachineName())
        << "Admin should be able to view specific equipment name";

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanViewMembersAllowedToUseEquipment)
{
    Wt::Dbo::Transaction t(database->session());

    Wt::Dbo::ptr<Certification> bridgeportCert;
    auto allCerts = admin->listAllCertifications();
    for (auto& cert : allCerts) {
        if (cert->getMachineName() == "Bridgeport Mill") {
            bridgeportCert = cert;
            break;
        }
    }
    ASSERT_TRUE(bridgeportCert);

    std::vector<std::string> certifiedForMill;
    auto allUsers = admin->listAllUsers();
    for (auto& user : allUsers) {
        if (user->hasCertification(bridgeportCert->getId())) {
            certifiedForMill.push_back(user->getName());
        }
    }

    EXPECT_EQ(1U, certifiedForMill.size())
        << "Admin should see members allowed to use equipment";
    EXPECT_EQ("Carl Williams", certifiedForMill[0])
        << "Only Carl should be certified for Bridgeport Mill";

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanSearchEquipmentPartialMatch)
{
    Wt::Dbo::Transaction t(database->session());

    auto allCerts = admin->listAllCertifications();

    std::vector<Wt::Dbo::ptr<Certification>> matchingEquipment;
    for (auto& cert : allCerts) {
        if (cert->getMachineName().find("Shop") != std::string::npos) {
            matchingEquipment.push_back(cert);
        }
    }

    EXPECT_EQ(1U, matchingEquipment.size());
    EXPECT_EQ("ShopBot PRSalpha", matchingEquipment[0]->getMachineName());

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanCountUsersPerEquipment)
{
    Wt::Dbo::Transaction t(database->session());

    std::vector<Wt::Dbo::ptr<Certification>> allCerts = {
        cert3DPrinter, certLaser, certCNC, certMill
    };
    std::vector<Wt::Dbo::ptr<User>> allUsers = { userAlice, userBob, userCarl, userDiana };

    std::map<std::string, int> usersPerEquipment;

    for (auto& cert : allCerts) {
        int count = 0;
        for (auto& user : allUsers) {
            if (user->hasCertification(cert->getId())) {
                count++;
            }
        }
        usersPerEquipment[cert->getMachineName()] = count;
    }

    EXPECT_EQ(3, usersPerEquipment["Ultimaker 3"])
        << "3 users certified for Ultimaker 3";
    EXPECT_EQ(2, usersPerEquipment["Epilog Helix"])
        << "2 users certified for Epilog Helix";
    EXPECT_EQ(2, usersPerEquipment["ShopBot PRSalpha"])
        << "2 users certified for ShopBot PRSalpha";
    EXPECT_EQ(1, usersPerEquipment["Bridgeport Mill"])
        << "1 user certified for Bridgeport Mill";

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, AdminCanViewCompleteEquipmentDetails)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = admin->findCertificationById("cert3d");
    ASSERT_TRUE(cert);

    EXPECT_EQ("Ultimaker 3", cert->getMachineName());

    EXPECT_EQ("3D Printer Certification", cert->getName());

    std::vector<std::string> certifiedMembers;
    auto allUsers = admin->listAllUsers();
    for (auto& user : allUsers) {
        if (user->hasCertification(cert->getId())) {
            certifiedMembers.push_back(user->getName());
        }
    }

    EXPECT_EQ(3U, certifiedMembers.size());

    t.commit();
}

TEST_F(AdminSearchIntegrationTest, ComprehensiveSearchFunctionality)
{
    Wt::Dbo::Transaction t(database->session());

    auto userResults = admin->searchUsers("Johnson");
    EXPECT_EQ(1U, userResults.size()) << "Should find Alice Johnson";

    auto specificUser = admin->findUserById("bob");
    ASSERT_TRUE(specificUser);
    EXPECT_EQ("Bob Smith", specificUser->getName());

    auto allUsers = admin->listAllUsers();
    EXPECT_EQ(4U, allUsers.size());

    auto allCerts = admin->listAllCertifications();
    EXPECT_EQ(4U, allCerts.size());

    t.commit();
}

} // namespace
