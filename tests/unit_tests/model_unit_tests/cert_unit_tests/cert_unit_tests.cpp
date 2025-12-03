#include <gtest/gtest.h>

#include "certification.h"

namespace {

class CertificationTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        // Setup common test data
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

    // Default constructor should create valid object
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

    // ID should remain constant after creation
    EXPECT_EQ(certId, cert.getId());

    // Modify other fields
    cert.setName("New Name");
    cert.setMachineName("New Machine");

    // ID should still be the same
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
    // ID should remain unchanged
    EXPECT_EQ(certId, cert.getId());
}

TEST_F(CertificationTest, EdgeCaseHandling)
{
    // Test with empty strings
    Certification cert("", "", "");

    EXPECT_EQ("", cert.getId());
    EXPECT_EQ("", cert.getName());
    EXPECT_EQ("", cert.getMachineName());

    // Test setting to non-empty values
    cert.setName("Valid Name");
    cert.setMachineName("Valid Machine");

    EXPECT_EQ("Valid Name", cert.getName());
    EXPECT_EQ("Valid Machine", cert.getMachineName());
}

} // namespace
