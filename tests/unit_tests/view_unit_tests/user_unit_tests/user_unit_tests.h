#include <Wt/Test/WTestEnvironment.h>
#include <gtest/gtest.h>

#include "../../../src/view/view/userView.h"

#ifndef USER_VIEW_TEST_H
#define USER_VIEW_TEST_H

class UserViewTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        env = std::make_unique<Wt::Test::WTestEnvironment>();
        testApp = std::make_unique<Wt::WApplication>(*env);
    }

    void TearDown() override
    {
        testApp.reset();
        env.reset();
    }

    std::unique_ptr<Wt::WApplication> testApp;
    std::unique_ptr<Wt::Test::WTestEnvironment> env;
};

#endif /* USER_VIEW_TEST_H */
