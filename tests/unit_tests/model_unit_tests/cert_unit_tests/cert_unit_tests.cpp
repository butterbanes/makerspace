#include <gtest/gtest.h>

#include "../../../src/model/include/certification.h"

namespace {

const std::string id = "13";
const std::string name = "Sewing Machine Certification";
const std::string machineName = "Sewing Machine";

TEST(Certification, ParameterizedConstructor)
{
    const Certification cert(id, name, machineName);
    const std::string certId = cert.getId();
    const std::string certName = cert.getName();
    const std::string certMachineName = cert.getMachineName();

    EXPECT_EQ(id, certId);
    EXPECT_EQ(name, certName);
    EXPECT_EQ(machineName, certMachineName);
}

TEST(Certification, GetID)
{
    const Certification cert(id, name, machineName);
    const std::string certId = cert.getId();

    EXPECT_EQ(id, certId);
}

TEST(Certification, GetName)
{
    const Certification cert(id, name, machineName);
    const std::string certName = cert.getName();

    EXPECT_EQ(name, certName);
}

TEST(Certification, GetMachineName)
{
    const Certification cert(id, name, machineName);
    const std::string certMachineName = cert.getMachineName();

    EXPECT_EQ(machineName, certMachineName);
}

TEST(Certification, SetName)
{
    Certification cert(id, name, machineName);
    const std::string diffName = "Bulldozer Certification";

    cert.setName(diffName);

    const std::string certName = cert.getName();

    EXPECT_EQ(diffName, certName);
}

TEST(Certification, SetMachineName)
{
    Certification cert(id, name, machineName);
    const std::string diffMachineName = "Bulldozer";

    cert.setMachineName(diffMachineName);

    const std::string certMachineName = cert.getMachineName();

    EXPECT_EQ(diffMachineName, certMachineName);
}

} // namespace
