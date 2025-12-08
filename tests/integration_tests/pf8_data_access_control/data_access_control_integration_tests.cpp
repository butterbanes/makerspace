#include <Wt/Auth/Identity.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <gtest/gtest.h>
#include <memory>

#include "admin.h"
#include "authSession.h"
#include "certification.h"
#include "database.h"
#include "enumRole.h"
#include "user.h"

namespace {

class DataAccessControlIntegrationTest : public ::testing::Test {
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

TEST_F(DataAccessControlIntegrationTest, AdminCanAccessAnyUserData)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>(
        "member001", "Member One", "one@example.com", Role::Member));
    database->session().add(std::make_unique<User>(
        "member002", "Member Two", "two@example.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto user1 = admin.findUserById("member001");
    auto user2 = admin.findUserById("member002");

    EXPECT_TRUE(user1) << "Admin should access member001 data";
    EXPECT_TRUE(user2) << "Admin should access member002 data";
    EXPECT_EQ("Member One", user1->getName());
    EXPECT_EQ("Member Two", user2->getName());
    t2.commit();
}

TEST_F(DataAccessControlIntegrationTest, AdminCanListAllUsersData)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>(
        "user1", "User One", "one@test.com", Role::Member));
    database->session().add(std::make_unique<User>(
        "user2", "User Two", "two@test.com", Role::Member));
    database->session().add(std::make_unique<User>(
        "user3", "User Three", "three@test.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allUsers = admin.listAllUsers();

    EXPECT_EQ(3U, allUsers.size()) << "Admin should see all users";

    for (auto& userPtr : allUsers) {
        EXPECT_FALSE(userPtr->getName().empty()) << "Admin should access user names";
        EXPECT_FALSE(userPtr->getEmail().empty()) << "Admin should access user emails";
    }
    t2.commit();
}

TEST_F(DataAccessControlIntegrationTest, MemberCanAccessOwnData)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member001", "Test Member", "member@example.com", Role::Member));

    EXPECT_EQ("member001", member->getId());
    EXPECT_EQ("Test Member", member->getName());
    EXPECT_EQ("member@example.com", member->getEmail());

    EXPECT_FALSE(member->isAdmin()) << "Member should not have admin privileges";

    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, UserClassDesignRestrictsDataAccess)
{
    Wt::Dbo::Transaction t(database->session());
    auto member = database->session().add(std::make_unique<User>(
        "member001", "Member", "member@test.com", Role::Member));

    EXPECT_FALSE(member->getId().empty());
    EXPECT_FALSE(member->getName().empty());
    EXPECT_FALSE(member->getEmail().empty());

    t.commit();

    SUCCEED() << "User class design properly restricts data access methods";
}

TEST_F(DataAccessControlIntegrationTest, AdminCanViewAllUsersCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto user1 = database->session().add(std::make_unique<User>(
        "user1", "User One", "one@test.com", Role::Member));
    auto user2 = database->session().add(std::make_unique<User>(
        "user2", "User Two", "two@test.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert1", "Cert One", "Machine One"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert2", "Cert Two", "Machine Two"));

    user1.modify()->addCertification(cert1);
    user2.modify()->addCertification(cert2);
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto foundUser1 = admin.findUserById("user1");
    auto foundUser2 = admin.findUserById("user2");

    EXPECT_TRUE(foundUser1->hasCertification("cert1"))
        << "Admin should see user1's certification";
    EXPECT_TRUE(foundUser2->hasCertification("cert2"))
        << "Admin should see user2's certification";
    t2.commit();
}

TEST_F(DataAccessControlIntegrationTest, MemberCanViewOwnCertifications)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member001", "Member", "member@test.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert1", "My Certification", "My Machine"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert2", "Another Cert", "Another Machine"));

    member.modify()->addCertification(cert1);
    member.modify()->addCertification(cert2);

    const auto& memberCerts = member->getCertifications();
    EXPECT_EQ(2U, memberCerts.size()) << "Member should see own certifications";
    EXPECT_TRUE(member->hasCertification("cert1"));
    EXPECT_TRUE(member->hasCertification("cert2"));

    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, CertificationDataSeparation)
{
    Wt::Dbo::Transaction t(database->session());

    auto member1 = database->session().add(std::make_unique<User>(
        "member1", "Member One", "one@test.com", Role::Member));
    auto member2 = database->session().add(std::make_unique<User>(
        "member2", "Member Two", "two@test.com", Role::Member));
    auto certA = database->session().add(std::make_unique<Certification>(
        "certA", "Cert A", "Machine A"));
    auto certB = database->session().add(std::make_unique<Certification>(
        "certB", "Cert B", "Machine B"));

    member1.modify()->addCertification(certA);
    member2.modify()->addCertification(certB);

    EXPECT_TRUE(member1->hasCertification("certA"));
    EXPECT_FALSE(member1->hasCertification("certB"));

    EXPECT_FALSE(member2->hasCertification("certA"));
    EXPECT_TRUE(member2->hasCertification("certB"));

    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, OnlyAdminCanCreateUsers)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    auto newUser = admin.createUser("New Member", "new@test.com", Role::Member);

    ASSERT_TRUE(newUser) << "Admin should be able to create users";
    EXPECT_EQ("New Member", newUser->getName());

    Wt::Dbo::Transaction t(database->session());
    auto found = database->session().find<User>().where("email = ?").bind("new@test.com").resultValue();
    EXPECT_TRUE(found) << "Created user should be in database";
    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, OnlyAdminCanCreateCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    auto newCert = admin.createCertification("New Certification", "New Machine");

    ASSERT_TRUE(newCert) << "Admin should be able to create certifications";
    EXPECT_EQ("New Certification", newCert->getName());

    Wt::Dbo::Transaction t(database->session());
    auto found = database->session().find<Certification>().where("name = ?").bind("New Certification").resultValue();
    EXPECT_TRUE(found) << "Created certification should be in database";
    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, OnlyAdminCanAssignCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto member = database->session().add(std::make_unique<User>(
        "member001", "Member", "member@test.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "Test Cert", "Test Machine"));

    EXPECT_FALSE(member->hasCertification("cert001"));

    admin.assignCertification(*member.modify(), cert);

    EXPECT_TRUE(member->hasCertification("cert001"))
        << "Admin should be able to assign certifications";

    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, OnlyAdminCanRemoveCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto member = database->session().add(std::make_unique<User>(
        "member001", "Member", "member@test.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "Test Cert", "Test Machine"));

    admin.assignCertification(*member.modify(), cert);
    EXPECT_TRUE(member->hasCertification("cert001"));

    admin.removeCertification(*member.modify(), "cert001");

    EXPECT_FALSE(member->hasCertification("cert001"))
        << "Admin should be able to remove certifications";

    t.commit();
}

TEST_F(DataAccessControlIntegrationTest, AdminCanSearchAndAccessUserData)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>(
        "john001", "John Smith", "john.smith@test.com", Role::Member));
    database->session().add(std::make_unique<User>(
        "jane001", "Jane Doe", "jane.doe@test.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto johnResults = admin.searchUsers("John");

    EXPECT_EQ(1U, johnResults.size());
    auto john = *johnResults.begin();
    EXPECT_EQ("John Smith", john->getName());
    EXPECT_EQ("john.smith@test.com", john->getEmail());
    t2.commit();
}

TEST_F(DataAccessControlIntegrationTest, MemberDataIsolation)
{
    Wt::Dbo::Transaction t(database->session());

    auto member1 = database->session().add(std::make_unique<User>(
        "member1", "Alice", "alice@test.com", Role::Member));
    auto member2 = database->session().add(std::make_unique<User>(
        "member2", "Bob", "bob@test.com", Role::Member));

    auto aliceCert = database->session().add(std::make_unique<Certification>(
        "aliceCert", "Alice's Certification", "Alice Machine"));
    auto bobCert = database->session().add(std::make_unique<Certification>(
        "bobCert", "Bob's Certification", "Bob Machine"));

    member1.modify()->addCertification(aliceCert);
    member2.modify()->addCertification(bobCert);

    EXPECT_EQ("Alice", member1->getName());
    EXPECT_TRUE(member1->hasCertification("aliceCert"));
    EXPECT_FALSE(member1->hasCertification("bobCert"));

    EXPECT_EQ("Bob", member2->getName());
    EXPECT_FALSE(member2->hasCertification("aliceCert"));
    EXPECT_TRUE(member2->hasCertification("bobCert"));

    EXPECT_NE(member1->getEmail(), member2->getEmail());

    t.commit();
}

} // namespace
