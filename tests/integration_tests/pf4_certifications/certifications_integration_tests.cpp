#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>

#include "admin.h"
#include "certification.h"
#include "database.h"
#include "enumRole.h"
#include "user.h"

namespace {

class CertificationsIntegrationTest : public ::testing::Test {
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
};

TEST_F(CertificationsIntegrationTest, CertificationsCanBeStoredForUser)
{
    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(
        "user001", "Test User", "test@example.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "3D Printer Certification", "Ultimaker 3"));

    user.modify()->addCertification(cert);

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrievedUser = database->session().find<User>().where("id = ?").bind("user001").resultValue();

    ASSERT_TRUE(retrievedUser);
    EXPECT_EQ(1U, retrievedUser->getCertifications().size());
    EXPECT_TRUE(retrievedUser->hasCertification("cert001"));
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, MultipleCertificationsStoredForUser)
{
    Wt::Dbo::Transaction t(database->session());

    auto user = database->session().add(std::make_unique<User>(
        "user001", "Multi-Cert User", "multicert@example.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert001", "3D Printer", "Ultimaker"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert002", "Laser Cutter", "Epilog"));
    auto cert3 = database->session().add(std::make_unique<Certification>(
        "cert003", "CNC Router", "ShopBot"));

    user.modify()->addCertification(cert1);
    user.modify()->addCertification(cert2);
    user.modify()->addCertification(cert3);

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrievedUser = database->session().find<User>().where("id = ?").bind("user001").resultValue();

    ASSERT_TRUE(retrievedUser);
    EXPECT_EQ(3U, retrievedUser->getCertifications().size());
    EXPECT_TRUE(retrievedUser->hasCertification("cert001"));
    EXPECT_TRUE(retrievedUser->hasCertification("cert002"));
    EXPECT_TRUE(retrievedUser->hasCertification("cert003"));
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, SameCertificationMultipleUsers)
{
    Wt::Dbo::Transaction t(database->session());

    auto user1 = database->session().add(std::make_unique<User>(
        "user001", "User One", "one@example.com", Role::Member));
    auto user2 = database->session().add(std::make_unique<User>(
        "user002", "User Two", "two@example.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "Shared Certification", "Shared Machine"));

    user1.modify()->addCertification(cert);
    user2.modify()->addCertification(cert);

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved1 = database->session().find<User>().where("id = ?").bind("user001").resultValue();
    auto retrieved2 = database->session().find<User>().where("id = ?").bind("user002").resultValue();

    EXPECT_TRUE(retrieved1->hasCertification("cert001"));
    EXPECT_TRUE(retrieved2->hasCertification("cert001"));
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, CertificationsPersistAcrossSessions)
{
    {
        Wt::Dbo::Transaction t(database->session());
        auto user = database->session().add(std::make_unique<User>(
            "persist001", "Persist User", "persist@example.com", Role::Member));
        auto cert = database->session().add(std::make_unique<Certification>(
            "certpersist", "Persistent Cert", "Machine"));
        user.modify()->addCertification(cert);
        t.commit();
    }

    {
        Wt::Dbo::Transaction t(database->session());
        auto user = database->session().find<User>().where("id = ?").bind("persist001").resultValue();

        ASSERT_TRUE(user) << "User should persist in database";
        EXPECT_TRUE(user->hasCertification("certpersist"))
            << "Certification should persist with user";
        t.commit();
    }
}

TEST_F(CertificationsIntegrationTest, AdminCanViewUserCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto user = database->session().add(std::make_unique<User>(
        "member001", "Member", "member@example.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert001", "Cert One", "Machine One"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert002", "Cert Two", "Machine Two"));

    user.modify()->addCertification(cert1);
    user.modify()->addCertification(cert2);
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto foundUser = admin.findUserById("member001");

    ASSERT_TRUE(foundUser) << "Admin should be able to find user";
    const auto& userCerts = foundUser->getCertifications();
    EXPECT_EQ(2U, userCerts.size()) << "Admin should see all user certifications";
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, AdminCanViewAllUsersCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto user1 = database->session().add(std::make_unique<User>(
        "user001", "User One", "one@example.com", Role::Member));
    auto user2 = database->session().add(std::make_unique<User>(
        "user002", "User Two", "two@example.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert001", "Cert One", "Machine One"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert002", "Cert Two", "Machine Two"));

    user1.modify()->addCertification(cert1);
    user2.modify()->addCertification(cert2);
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allUsers = admin.listAllUsers();

    int totalCerts = 0;
    for (auto& userPtr : allUsers) {
        totalCerts += userPtr->getCertifications().size();
    }

    EXPECT_EQ(2U, allUsers.size()) << "Admin should list all users";
    EXPECT_EQ(2, totalCerts) << "Admin should see certifications across all users";
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, AdminCanListAllCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<Certification>("cert001", "3D Printer", "Ultimaker"));
    database->session().add(std::make_unique<Certification>("cert002", "Laser Cutter", "Epilog"));
    database->session().add(std::make_unique<Certification>("cert003", "CNC Router", "ShopBot"));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allCerts = admin.listAllCertifications();

    EXPECT_EQ(3U, allCerts.size()) << "Admin should be able to list all certifications";
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, AdminCanFindCertificationById)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<Certification>(
        "findme", "Findable Cert", "Test Machine"));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto foundCert = admin.findCertificationById("findme");

    ASSERT_TRUE(foundCert) << "Admin should find certification by ID";
    EXPECT_EQ("Findable Cert", foundCert->getName());
    EXPECT_EQ("Test Machine", foundCert->getMachineName());
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, CertificationRemovalFromUser)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto user = database->session().add(std::make_unique<User>(
        "user001", "Test User", "test@example.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "Removable Cert", "Machine"));
    user.modify()->addCertification(cert);
    EXPECT_TRUE(user->hasCertification("cert001"));

    admin.removeCertification(*user.modify(), "cert001");

    EXPECT_FALSE(user->hasCertification("cert001"))
        << "Certification should be removed from user";
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrievedUser = database->session().find<User>().where("id = ?").bind("user001").resultValue();
    EXPECT_FALSE(retrievedUser->hasCertification("cert001"));
    t2.commit();
}

TEST_F(CertificationsIntegrationTest, CertificationDataAccuracy)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(
        "acc001", "Accurate Certification Name", "Accurate Machine Name"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<Certification>().where("id = ?").bind("acc001").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("acc001", retrieved->getId());
    EXPECT_EQ("Accurate Certification Name", retrieved->getName());
    EXPECT_EQ("Accurate Machine Name", retrieved->getMachineName());
    t2.commit();
}

} // namespace
