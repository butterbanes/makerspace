#include <gtest/gtest.h>

#include "../../../../src/model/include/certification.h"
#include "../../../../src/model/include/database.h"
#include "../../../../src/model/include/user.h"

#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <Wt/Dbo/ptr.h>

namespace {

class CertificationTest : public ::testing::Test {
protected:
    void SetUp() override
    {
    }

    const std::string certId = "cert123";
    const std::string certName = "3D Printer Certification";
    const std::string machineName = "3D Printer";
};

TEST_F(CertificationTest, ParameterizedConstructor)
{
    Certification cert(certId, certName, machineName);

    EXPECT_EQ(certId, cert.getId());
    EXPECT_EQ(certName, cert.getName());
    EXPECT_EQ(machineName, cert.getMachineName());
}

TEST_F(CertificationTest, DefaultConstructor)
{
    Certification cert;

    EXPECT_EQ("", cert.getId());
    EXPECT_EQ("", cert.getName());
    EXPECT_EQ("", cert.getMachineName());
}

TEST_F(CertificationTest, GettersWork)
{
    Certification cert(certId, certName, machineName);

    EXPECT_EQ(certId, cert.getId());
    EXPECT_EQ(certName, cert.getName());
    EXPECT_EQ(machineName, cert.getMachineName());
}

TEST_F(CertificationTest, ImmutableId)
{
    Certification cert(certId, certName, machineName);

    EXPECT_EQ(certId, cert.getId());

    cert.setName("New Name");
    cert.setMachineName("New Machine");

    EXPECT_EQ(certId, cert.getId());
}

TEST_F(CertificationTest, SettersWork)
{
    Certification cert(certId, certName, machineName);

    const std::string newName = "Advanced 3D Printer Certification";
    const std::string newMachineName = "Advanced 3D Printer";

    cert.setName(newName);
    cert.setMachineName(newMachineName);

    EXPECT_EQ(newName, cert.getName());
    EXPECT_EQ(newMachineName, cert.getMachineName());
    EXPECT_EQ(certId, cert.getId());
}

TEST_F(CertificationTest, EdgeCaseHandling)
{
    Certification cert("", "", "");

    EXPECT_EQ("", cert.getId());
    EXPECT_EQ("", cert.getName());
    EXPECT_EQ("", cert.getMachineName());

    cert.setName("Valid Name");
    cert.setMachineName("Valid Machine");

    EXPECT_EQ("Valid Name", cert.getName());
    EXPECT_EQ("Valid Machine", cert.getMachineName());
}

TEST_F(CertificationTest, LongStrings)
{
    const std::string longId = std::string(100, 'a');
    const std::string longName = std::string(200, 'b');
    const std::string longMachineName = std::string(150, 'c');

    Certification cert(longId, longName, longMachineName);

    EXPECT_EQ(longId, cert.getId());
    EXPECT_EQ(longName, cert.getName());
    EXPECT_EQ(longMachineName, cert.getMachineName());
}

TEST_F(CertificationTest, SpecialCharacters)
{
    const std::string specialId = "cert-123_@#$%";
    const std::string specialName = "Certification & Training (Advanced)";
    const std::string specialMachineName = "Machine-Name/Model#2024";

    Certification cert(specialId, specialName, specialMachineName);

    EXPECT_EQ(specialId, cert.getId());
    EXPECT_EQ(specialName, cert.getName());
    EXPECT_EQ(specialMachineName, cert.getMachineName());
}

TEST_F(CertificationTest, SetNameMultipleTimes)
{
    Certification cert(certId, certName, machineName);

    cert.setName("First Name");
    EXPECT_EQ("First Name", cert.getName());

    cert.setName("Second Name");
    EXPECT_EQ("Second Name", cert.getName());

    cert.setName("Third Name");
    EXPECT_EQ("Third Name", cert.getName());

    EXPECT_EQ(certId, cert.getId());
}

TEST_F(CertificationTest, SetMachineNameMultipleTimes)
{
    Certification cert(certId, certName, machineName);

    cert.setMachineName("Machine 1");
    EXPECT_EQ("Machine 1", cert.getMachineName());

    cert.setMachineName("Machine 2");
    EXPECT_EQ("Machine 2", cert.getMachineName());

    cert.setMachineName("Machine 3");
    EXPECT_EQ("Machine 3", cert.getMachineName());

    EXPECT_EQ(certId, cert.getId());
}

TEST_F(CertificationTest, SetBothFields)
{
    Certification cert(certId, certName, machineName);

    cert.setName("Updated Name");
    cert.setMachineName("Updated Machine");

    EXPECT_EQ("Updated Name", cert.getName());
    EXPECT_EQ("Updated Machine", cert.getMachineName());
    EXPECT_EQ(certId, cert.getId());
}

TEST_F(CertificationTest, WhitespaceHandling)
{
    const std::string idWithSpaces = "  cert123  ";
    const std::string nameWithSpaces = "  3D Printer Certification  ";
    const std::string machineWithSpaces = "  3D Printer  ";

    Certification cert(idWithSpaces, nameWithSpaces, machineWithSpaces);

    EXPECT_EQ(idWithSpaces, cert.getId());
    EXPECT_EQ(nameWithSpaces, cert.getName());
    EXPECT_EQ(machineWithSpaces, cert.getMachineName());
}

TEST_F(CertificationTest, UnicodeCharacters)
{
    const std::string unicodeId = "cert-测试-123";
    const std::string unicodeName = "Certificación de Impresora 3D";
    const std::string unicodeMachine = "เครื่องพิมพ์ 3D";

    Certification cert(unicodeId, unicodeName, unicodeMachine);

    EXPECT_EQ(unicodeId, cert.getId());
    EXPECT_EQ(unicodeName, cert.getName());
    EXPECT_EQ(unicodeMachine, cert.getMachineName());
}

class CertificationDatabaseTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        database = std::make_unique<Database>(":memory:");

        database->session().mapClass<Certification>("certifications");
        database->session().mapClass<User>("users");
        database->session().mapClass<AuthInfo>("auth_info");
        database->session().mapClass<AuthInfo::AuthIdentityType>("auth_identity");
        database->session().mapClass<AuthInfo::AuthTokenType>("auth_token");

        database->session().createTables();
    }

    void TearDown() override
    {
        database.reset();
    }

    std::unique_ptr<Database> database;
};

TEST_F(CertificationDatabaseTest, PersistAndLoad)
{
    const std::string certId = "cert001";
    const std::string certName = "3D Printer Certification";
    const std::string machineName = "Ultimaker 3";

    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(certId, certName, machineName));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto loadedCert = database->session().find<Certification>().where("id = ?").bind(certId).resultValue();

    ASSERT_TRUE(loadedCert);
    EXPECT_EQ(certId, loadedCert->getId());
    EXPECT_EQ(certName, loadedCert->getName());
    EXPECT_EQ(machineName, loadedCert->getMachineName());
    t2.commit();
}

TEST_F(CertificationDatabaseTest, UpdateFields)
{
    const std::string certId = "cert002";
    const std::string originalName = "Original Name";
    const std::string originalMachine = "Original Machine";
    const std::string updatedName = "Updated Name";
    const std::string updatedMachine = "Updated Machine";

    Wt::Dbo::Transaction t(database->session());

    auto cert = database->session().add(std::make_unique<Certification>(certId, originalName, originalMachine));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto certToUpdate = database->session().find<Certification>().where("id = ?").bind(certId).resultValue();
    ASSERT_TRUE(certToUpdate);

    certToUpdate.modify()->setName(updatedName);
    certToUpdate.modify()->setMachineName(updatedMachine);
    t2.commit();

    Wt::Dbo::Transaction t3(database->session());
    auto updatedCert = database->session().find<Certification>().where("id = ?").bind(certId).resultValue();
    ASSERT_TRUE(updatedCert);
    EXPECT_EQ(certId, updatedCert->getId());
    EXPECT_EQ(updatedName, updatedCert->getName());
    EXPECT_EQ(updatedMachine, updatedCert->getMachineName());
    t3.commit();
}

TEST_F(CertificationDatabaseTest, FindNonExistent)
{
    Wt::Dbo::Transaction t(database->session());
    auto cert = database->session().find<Certification>().where("id = ?").bind("non-existent").resultValue();
    EXPECT_FALSE(cert);
    t.commit();
}

TEST_F(CertificationDatabaseTest, MultipleCertifications)
{
    Wt::Dbo::Transaction t(database->session());

    database->session().add(std::make_unique<Certification>("cert1", "Cert 1", "Machine 1"));
    database->session().add(std::make_unique<Certification>("cert2", "Cert 2", "Machine 2"));
    database->session().add(std::make_unique<Certification>("cert3", "Cert 3", "Machine 3"));
    t.commit();

    Wt::Dbo::Transaction t2(database->session());
    auto allCerts = database->session().find<Certification>();
    size_t count = 0;
    for (const auto& cert : allCerts.resultList()) {
        count++;
        EXPECT_TRUE(cert->getId() == "cert1" || cert->getId() == "cert2" || cert->getId() == "cert3");
    }
    EXPECT_EQ(3U, count);
    t2.commit();
}

} // namespace
