#ifndef AUTH_WIDGET_UNIT_TESTS_H
#define AUTH_WIDGET_UNIT_TESTS_H

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <gtest/gtest.h>

#include "../../../../src/model/include/authSession.h"
#include "../../../../src/model/include/database.h"
#include "../../../../src/view/Makerspace.h"
#include "../../../../src/view/authWidget.h"

class AuthWidgetTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        AuthSession::configureAuth();

        database = std::make_unique<Database>(":memory:");
        database->createTables();

        authSession = std::make_unique<AuthSession>(*database);
        authSession->createTables();

        env = std::make_unique<Wt::Test::WTestEnvironment>();
        testApp = std::make_unique<Wt::WApplication>(*env);
    }

    void TearDown() override
    {
        testApp.reset();
        env.reset();
        authSession.reset();
        database.reset();
    }

    std::unique_ptr<Wt::WApplication> testApp;
    std::unique_ptr<Wt::Test::WTestEnvironment> env;
    std::unique_ptr<Database> database;
    std::unique_ptr<AuthSession> authSession;
};

#endif /* AUTH_WIDGET_UNIT_TESTS_H */
