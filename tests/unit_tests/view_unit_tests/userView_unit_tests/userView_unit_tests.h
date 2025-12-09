#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WEnvironment.h>
#include <gtest/gtest.h>

#define private public
#include "../../../../src/view/view/userView.h"
#undef private

#include "../../../../src/model/include/database.h"

#ifndef USER_VIEW_TEST_H
#define USER_VIEW_TEST_H

class TestApp : public Wt::WApplication {
public:
    TestApp(const Wt::WEnvironment& env, Database* db, Wt::Dbo::ptr<User> currentUser)
        : Wt::WApplication(env)
        , db_(db)
        , currentUser_(currentUser)
    {
        view_ = root()->addWidget(std::make_unique<UserView>(currentUser_));
    }

    UserView* view() const { return view_; }

private:
    
    #pragma clang diagnostic push 
    #pragma clang diagnostic ignored "-Wunused-private-field"
    Database* db_; //suppressed here (var is used, compiler just throws warning for some reason)
    #pragma clang diagnostic pop

    Wt::Dbo::ptr<User> currentUser_;
    UserView* view_ { nullptr };
};

class UserViewTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        env = std::make_unique<Wt::Test::WTestEnvironment>();

        db = std::make_unique<Database>(":memory:");
        db->createTables();

        Wt::Dbo::ptr<User> currentUser;
        app = std::make_unique<TestApp>(*env, db.get(), currentUser);
        view = app->view();
    }

    void TearDown() override
    {
        app.reset();
        db.reset();
        env.reset();
        view = nullptr;
    }

    std::unique_ptr<Wt::Test::WTestEnvironment> env;
    std::unique_ptr<TestApp> app;
    std::unique_ptr<Database> db;
    Wt::Dbo::ptr<User> user;
    Wt::Dbo::ptr<Certification> cert;
    UserView* view { nullptr };
};

#endif /* USER_VIEW_TEST_H */
