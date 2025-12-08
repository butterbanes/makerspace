#include <Wt/Auth/Identity.h>
#include <Wt/Auth/PasswordService.h>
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

class RecordStructureIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        database = std::make_unique<Database>(":memory:");
        database->createTables();

        authSession = std::make_unique<AuthSession>(*database);
        authSession->createTables();
    }

    void TearDown() override
    {
        authSession.reset();
        database.reset();
    }

    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

TEST_F(RecordStructureIntegrationTest, MemberRecordIncludesUserId)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member_id_001", "Test Member", "member@test.com", Role::Member));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("member_id_001").resultValue();

    ASSERT_TRUE(retrieved) << "Member should be found by id";
    EXPECT_EQ("member_id_001", retrieved->getId()) << "Member record should include user id";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, MemberRecordIncludesName)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member002", "John Member Doe", "john@test.com", Role::Member));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("member002").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("John Member Doe", retrieved->getName()) << "Member record should include name";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, MemberRecordIncludesUserType)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member003", "Type Test", "type@test.com", Role::Member));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("member003").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_FALSE(retrieved->isAdmin()) << "Member record should store Member user type";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, MemberRecordIncludesCertifications)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member004", "Certified Member", "certified@test.com", Role::Member));
    auto cert1 = database->session().add(std::make_unique<Certification>(
        "cert001", "Cert One", "Machine One"));
    auto cert2 = database->session().add(std::make_unique<Certification>(
        "cert002", "Cert Two", "Machine Two"));

    member.modify()->addCertification(cert1);
    member.modify()->addCertification(cert2);

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("member004").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ(2U, retrieved->getCertifications().size())
        << "Member record should include list of certifications";
    EXPECT_TRUE(retrieved->hasCertification("cert001"));
    EXPECT_TRUE(retrieved->hasCertification("cert002"));
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, CompleteMemberRecordStructure)
{
    Wt::Dbo::Transaction t(database->session());

    auto member = database->session().add(std::make_unique<User>(
        "member_complete", "Complete Member", "complete@test.com", Role::Member));
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert_complete", "Complete Cert", "Complete Machine"));

    member.modify()->addCertification(cert);

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("member_complete").resultValue();

    ASSERT_TRUE(retrieved);

    EXPECT_EQ("member_complete", retrieved->getId()) << "Has user id";
    EXPECT_EQ("Complete Member", retrieved->getName()) << "Has name";
    EXPECT_FALSE(retrieved->isAdmin()) << "Has user type (Member)";
    EXPECT_EQ(1U, retrieved->getCertifications().size()) << "Has certifications list";

    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, AdminRecordIncludesCredentials)
{
    Wt::Dbo::Transaction t(*authSession);

    auto admin = authSession->add(std::make_unique<User>(
        "admin001", "Admin User", "admin@test.com", Role::Admin));

    Wt::Auth::User authUser = authSession->users().registerNew();
    authUser.addIdentity(Wt::Auth::Identity::LoginName, "admin@test.com");
    AuthSession::passwordAuth().updatePassword(authUser, "AdminPass123!");

    auto authInfo = authSession->find<AuthInfo>()
                        .where("id = ?")
                        .bind(std::stol(authUser.id()))
                        .resultValue();
    if (authInfo) {
        authInfo.modify()->setUser(admin);
    }

    t.commit();

    Wt::Auth::User foundAuth = authSession->users().findWithIdentity(
        Wt::Auth::Identity::LoginName, "admin@test.com");

    EXPECT_TRUE(foundAuth.isValid()) << "Admin should have stored credentials";

    auto passResult = AuthSession::passwordAuth().verifyPassword(foundAuth, "AdminPass123!");
    EXPECT_EQ(Wt::Auth::PasswordResult::PasswordValid, passResult)
        << "Admin credentials should be verifiable";
}

TEST_F(RecordStructureIntegrationTest, AdminRecordIncludesPrivileges)
{
    Role adminRole = Role::Admin;
    Admin admin("admin002", "Privileged Admin", "priv@test.com", adminRole, *database);

    Wt::Dbo::Transaction t(database->session());
    database->session().add(std::make_unique<User>(
        "testuser", "Test", "test@test.com", Role::Member));
    database->session().add(std::make_unique<Certification>(
        "testcert", "Test Cert", "Machine"));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto users = admin.listAllUsers();
    auto certs = admin.listAllCertifications();
    EXPECT_GE(users.size(), 1U) << "Admin has privilege to list users";
    EXPECT_GE(certs.size(), 1U) << "Admin has privilege to list certifications";
    t2.commit();

    auto newUser = admin.createUser("New User", "new@test.com", Role::Member);
    EXPECT_TRUE(newUser) << "Admin has privilege to create users";

    auto newCert = admin.createCertification("New Cert", "New Machine");
    EXPECT_TRUE(newCert) << "Admin has privilege to create certifications";
}

TEST_F(RecordStructureIntegrationTest, AdminRecordIncludesUserId)
{
    Wt::Dbo::Transaction t(database->session());

    auto admin = database->session().add(std::make_unique<User>(
        "admin_id_003", "Admin ID Test", "adminid@test.com", Role::Admin));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("admin_id_003").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("admin_id_003", retrieved->getId()) << "Admin record should include user id";
    EXPECT_TRUE(retrieved->isAdmin()) << "Should be admin user type";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, AdminRecordIncludesUserName)
{
    Wt::Dbo::Transaction t(database->session());

    auto admin = database->session().add(std::make_unique<User>(
        "admin004", "Administrator Name Test", "adminname@test.com", Role::Admin));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<User>().where("id = ?").bind("admin004").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("Administrator Name Test", retrieved->getName())
        << "Admin record should include user name";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, CertificationRecordIncludesName)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(
        "cert_name_001", "3D Printer Certification", "Ultimaker 3"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<Certification>().where("id = ?").bind("cert_name_001").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("3D Printer Certification", retrieved->getName())
        << "Certification record should include certification name";
    t2.commit();
}

// PF-11: Test Certification record includes equipment name
TEST_F(RecordStructureIntegrationTest, CertificationRecordIncludesEquipmentName)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(
        "cert_equip_001", "Laser Cutter Certification", "Epilog Laser Cutter"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<Certification>().where("id = ?").bind("cert_equip_001").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("Epilog Laser Cutter", retrieved->getMachineName())
        << "Certification record should include equipment name tied to certification";
    t2.commit();
}

// PF-11: Test Certification record includes list of members (via User relationship)
TEST_F(RecordStructureIntegrationTest, CertificationRecordIncludesMembersList)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(
        "cert_members_001", "Shared Certification", "Shared Equipment"));

    auto member1 = database->session().add(std::make_unique<User>(
        "member1", "Member One", "one@test.com", Role::Member));
    auto member2 = database->session().add(std::make_unique<User>(
        "member2", "Member Two", "two@test.com", Role::Member));
    auto member3 = database->session().add(std::make_unique<User>(
        "member3", "Member Three", "three@test.com", Role::Member));

    // Assign certification to members
    member1.modify()->addCertification(cert);
    member2.modify()->addCertification(cert);
    member3.modify()->addCertification(cert);

    t.commit();

    // Verify we can find members with this certification
    Wt::Dbo::Transaction t2(database->session());

    // Count members who have this certification
    int certifiedMemberCount = 0;
    auto allUsers = database->session().find<User>();
    for (auto& user : allUsers.resultList()) {
        if (user->hasCertification("cert_members_001")) {
            certifiedMemberCount++;
        }
    }

    EXPECT_EQ(3, certifiedMemberCount)
        << "Certification should be associated with list of members";
    t2.commit();
}

// ============================================================================
// PF-12: Equipment Record Structure Tests
// Note: Equipment is represented through the Certification's machineName field
// ============================================================================

// PF-12: Test Equipment name is stored (via Certification machineName)
TEST_F(RecordStructureIntegrationTest, EquipmentRecordIncludesName)
{
    Wt::Dbo::Transaction t(database->session());

    // Equipment is stored as part of Certification (machineName field)
    auto cert = database->session().add(std::make_unique<Certification>(
        "cert_eq001", "CNC Certification", "ShopBot CNC Router"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<Certification>().where("id = ?").bind("cert_eq001").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("ShopBot CNC Router", retrieved->getMachineName())
        << "Equipment name should be stored";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, EquipmentDescriptionThroughCertification)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(
        "cert_desc001", "Safety Training for Milling Machine Operation", "Bridgeport Mill"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto retrieved = database->session().find<Certification>().where("machine_name = ?").bind("Bridgeport Mill").resultValue();

    ASSERT_TRUE(retrieved);
    EXPECT_EQ("Safety Training for Milling Machine Operation", retrieved->getName());
    EXPECT_EQ("Bridgeport Mill", retrieved->getMachineName());
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, EquipmentCertifiedMembersList)
{
    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(
        "laserCert", "Laser Cutter Operation", "Epilog Laser"));

    auto user1 = database->session().add(std::make_unique<User>(
        "user1", "User One", "one@test.com", Role::Member));
    auto user2 = database->session().add(std::make_unique<User>(
        "user2", "User Two", "two@test.com", Role::Member));

    user1.modify()->addCertification(cert);
    user2.modify()->addCertification(cert);

    t.commit();

    Wt::Dbo::Transaction t2(database->session());

    auto laserCert = database->session().find<Certification>().where("machine_name = ?").bind("Epilog Laser").resultValue();
    ASSERT_TRUE(laserCert);

    int certifiedCount = 0;
    auto allUsers = database->session().find<User>();
    for (auto& user : allUsers.resultList()) {
        if (user->hasCertification(laserCert->getId())) {
            certifiedCount++;
        }
    }

    EXPECT_EQ(2, certifiedCount)
        << "Equipment should have list of certified members";
    t2.commit();
}

TEST_F(RecordStructureIntegrationTest, MultipleEquipmentItems)
{
    Wt::Dbo::Transaction t(database->session());

    database->session().add(std::make_unique<Certification>(
        "cert3d", "3D Printing", "Ultimaker 3"));
    database->session().add(std::make_unique<Certification>(
        "certLaser", "Laser Cutting", "Epilog Helix"));
    database->session().add(std::make_unique<Certification>(
        "certCNC", "CNC Routing", "ShopBot PRSalpha"));
    database->session().add(std::make_unique<Certification>(
        "certMill", "Milling", "Bridgeport"));

    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allCerts = database->session().find<Certification>();

    EXPECT_EQ(4U, allCerts.resultList().size())
        << "Multiple equipment items should be stored";

    std::set<std::string> machineNames;
    for (auto& cert : allCerts.resultList()) {
        machineNames.insert(cert->getMachineName());
    }
    EXPECT_EQ(4U, machineNames.size())
        << "Each equipment should have unique identifier";

    t2.commit();
}

} // namespace
