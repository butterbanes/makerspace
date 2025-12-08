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

class UserTypesPermissionsIntegrationTest : public ::testing::Test {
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

TEST_F(UserTypesPermissionsIntegrationTest, AdminUserTypeIsAvailable)
{
    Role adminRole = Role::Admin;

    Wt::Dbo::Transaction t(database->session());
    auto adminUser = database->session().add(std::make_unique<User>(
        "admin001", "Admin User", "admin@example.com", adminRole));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    EXPECT_TRUE(adminUser->isAdmin()) << "Admin user type should be available";
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, MemberUserTypeIsAvailable)
{
    Role memberRole = Role::Member;

    Wt::Dbo::Transaction t(database->session());
    auto memberUser = database->session().add(std::make_unique<User>(
        "member001", "Member User", "member@example.com", memberRole));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    EXPECT_FALSE(memberUser->isAdmin()) << "Member user type should be available (not admin)";
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, BothUserTypesCoexist)
{
    Wt::Dbo::Transaction t(database->session());
    auto admin = database->session().add(std::make_unique<User>(
        "admin001", "Admin", "admin@test.com", Role::Admin));
    auto member = database->session().add(std::make_unique<User>(
        "member001", "Member", "member@test.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allUsers = database->session().find<User>();
    EXPECT_EQ(2U, allUsers.resultList().size());

    EXPECT_TRUE(admin->isAdmin());
    EXPECT_FALSE(member->isAdmin());
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanAddMembers)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    auto newMember = admin.createUser("New Member", "newmember@example.com", Role::Member);

    ASSERT_TRUE(newMember) << "Admin should be able to add members";
    EXPECT_EQ("New Member", newMember->getName());
    EXPECT_EQ("newmember@example.com", newMember->getEmail());
    EXPECT_FALSE(newMember->isAdmin());
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanAddCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    auto newCert = admin.createCertification("3D Printer Certification", "Ultimaker 3");

    ASSERT_TRUE(newCert) << "Admin should be able to add certifications";
    EXPECT_EQ("3D Printer Certification", newCert->getName());
    EXPECT_EQ("Ultimaker 3", newCert->getMachineName());
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanEditMembersCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto member = database->session().add(std::make_unique<User>(
        "member001", "Test Member", "member@test.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "Laser Cutter", "Epilog Laser"));

    EXPECT_TRUE(member->getCertifications().empty());

    admin.assignCertification(*member.modify(), cert);

    EXPECT_EQ(1U, member->getCertifications().size());
    EXPECT_TRUE(member->hasCertification("cert001"));
    t.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanDeleteMemberCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    auto member = database->session().add(std::make_unique<User>(
        "member001", "Test Member", "member@test.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert001", "CNC Router", "ShopBot"));

    admin.assignCertification(*member.modify(), cert);
    EXPECT_TRUE(member->hasCertification("cert001"));

    admin.removeCertification(*member.modify(), "cert001");

    EXPECT_FALSE(member->hasCertification("cert001"));
    t.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanListAllUsers)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>("user1", "User One", "one@test.com", Role::Member));
    database->session().add(std::make_unique<User>("user2", "User Two", "two@test.com", Role::Member));
    database->session().add(std::make_unique<User>("user3", "User Three", "three@test.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allUsers = admin.listAllUsers();
    EXPECT_EQ(3U, allUsers.size()) << "Admin should be able to list all users";
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanListAllCertifications)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<Certification>("cert1", "Cert One", "Machine 1"));
    database->session().add(std::make_unique<Certification>("cert2", "Cert Two", "Machine 2"));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allCerts = admin.listAllCertifications();
    EXPECT_EQ(2U, allCerts.size()) << "Admin should be able to list all certifications";
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanAddAdminUsers)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Original Admin", "admin@example.com", adminRole, *database);

    auto newAdmin = admin.createUser("New Admin", "newadmin@example.com", Role::Admin);

    ASSERT_TRUE(newAdmin) << "Admin should be able to create admin users";
    EXPECT_TRUE(newAdmin->isAdmin()) << "New user should have admin role";
}

TEST_F(UserTypesPermissionsIntegrationTest, MemberCanViewOwnCertifications)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member001", "Test Member", "member@test.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert001", "3D Printer", "Ultimaker"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert002", "Laser Cutter", "Epilog"));

    member.modify()->addCertification(cert1);
    member.modify()->addCertification(cert2);

    const auto& memberCerts = member->getCertifications();
    EXPECT_EQ(2U, memberCerts.size()) << "Member should be able to view own certifications";
    EXPECT_TRUE(member->hasCertification("cert001"));
    EXPECT_TRUE(member->hasCertification("cert002"));

    t.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, MemberUserDesignRestrictsAccess)
{
    Wt::Dbo::Transaction t(database->session());

    auto member1 = database->session().add(std::make_unique<User>(
        "member001", "Member One", "one@test.com", Role::Member));
    auto member2 = database->session().add(std::make_unique<User>(
        "member002", "Member Two", "two@test.com", Role::Member));

    EXPECT_EQ("member001", member1->getId());
    EXPECT_EQ("member002", member2->getId());

    EXPECT_FALSE(member1->isAdmin()) << "Member should not have admin privileges";
    EXPECT_FALSE(member2->isAdmin()) << "Member should not have admin privileges";

    t.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, MemberRoleIsPersisted)
{
    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>(
        "member001", "Persisted Member", "persist@test.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("member001").resultValue();

    ASSERT_TRUE(retrieved) << "Member should be retrievable from database";
    EXPECT_FALSE(retrieved->isAdmin()) << "Retrieved member should still be non-admin";
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminRoleIsPersisted)
{
    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>(
        "admin001", "Persisted Admin", "admin@test.com", Role::Admin));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("admin001").resultValue();

    ASSERT_TRUE(retrieved) << "Admin should be retrievable from database";
    EXPECT_TRUE(retrieved->isAdmin()) << "Retrieved admin should still be admin";
    t2.commit();
}

TEST_F(UserTypesPermissionsIntegrationTest, AdminCanSearchUsers)
{
    Role adminRole = Role::Admin;
    Admin admin("admin001", "Admin User", "admin@example.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>("user1", "John Smith", "john@test.com", Role::Member));
    database->session().add(std::make_unique<User>("user2", "Jane Doe", "jane@test.com", Role::Member));
    database->session().add(std::make_unique<User>("user3", "Bob Smith", "bob@test.com", Role::Member));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto smithResults = admin.searchUsers("Smith");
    EXPECT_EQ(2U, smithResults.size()) << "Admin should find 2 users with 'Smith'";

    auto janeResults = admin.searchUsers("Jane");
    EXPECT_EQ(1U, janeResults.size()) << "Admin should find 1 user named 'Jane'";
    t2.commit();
}

} // namespace
