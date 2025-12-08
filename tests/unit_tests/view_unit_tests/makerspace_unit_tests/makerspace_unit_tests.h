#include <Wt/Auth/Identity.h>
#include <Wt/Test/WTestEnvironment.h>
#include <gtest/gtest.h>
#include <sstream>
#include <string>

#include "../../../../src/view/Makerspace.h"
#include "../../../../src/view/authWidget.h"
#include "../../../../src/view/registrationWidget.h"

#ifndef MAKERSPACE_TEST_H
#define MAKERSPACE_TEST_H

class MakerspaceTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        env = std::make_unique<Wt::Test::WTestEnvironment>();
    }

    void TearDown() override
    {
        makerspace.reset();
        env.reset();
    }

    std::unique_ptr<MakerSpace> makerspace;
    std::unique_ptr<Wt::Test::WTestEnvironment> env;
};

#endif /* MAKERSPACE_TEST_H */
