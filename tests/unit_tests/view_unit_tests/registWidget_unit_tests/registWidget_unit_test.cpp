#include <gtest/gtest.h>

#include "registrationWidget.h"
#include "userDetailsModel.h"
#include "authSession.h"
#include "database.h"

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WComboBox.h>
#include <Wt/WFormModel.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Auth/User.h>
#include <Wt/Auth/RegistrationModel.h>
#include <Wt/Auth/PasswordService.h>

class TestApp : public Wt::WApplication {
    public:
        TestApp(const Wt::WEnvironment& env, AuthSession* session)
            : Wt::WApplication(env)
        , session_(session)
        {
            setTitle("RegistrationWidget Test App");
        }

        AuthSession* session_;
};

class TestRegistrationWidget : public RegistrationWidget {
    public:
        explicit TestRegistrationWidget(AuthSession& session)
            : RegistrationWidget(session, nullptr) {}
        
        using RegistrationWidget::registerUserDetails;
	using RegistrationWidget::doRegister;
	using RegistrationWidget::validate;
        using Wt::Auth::RegistrationWidget::setModel;
};

class RegistrationWidgetTest : public ::testing::Test {
    protected:
        std::unique_ptr<Database> db;
        std::unique_ptr<AuthSession> authSession;
        std::unique_ptr<Wt::Test::WTestEnvironment> env;
        std::unique_ptr<TestApp> app;

        void SetUp() override 
        {
            AuthSession::configureAuth();
            db = std::make_unique<Database>(":memory:");
            db->createTables();

            authSession = std::make_unique<AuthSession>(*db);
            authSession->createTables();

            env = std::make_unique<Wt::Test::WTestEnvironment>();
            app = std::make_unique<TestApp>(*env, authSession.get());
        }

        void TearDown() override
        {
	    app.reset();
            env.reset();
            authSession.reset();
            db.reset();
        }
};

TEST_F(RegistrationWidgetTest, Constructor)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));

    ASSERT_NE(widget, nullptr);

    auto base = dynamic_cast<Wt::Auth::RegistrationWidget*>(widget);
    ASSERT_NE(base, nullptr);
}

TEST_F(RegistrationWidgetTest, CreateFormWidet_Name)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));
    auto w = widget->createFormWidget(UserDetailsModel::NameField);
    ASSERT_NE(w, nullptr);

    auto edit = dynamic_cast<Wt::WLineEdit*>(w.get());
    ASSERT_NE(edit, nullptr);
    EXPECT_EQ(edit->placeholderText().toUTF8(), "Enter your full name");
}

TEST_F(RegistrationWidgetTest, CreateFormWidget_Role)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));
    auto w = widget->createFormWidget(UserDetailsModel::RoleField);
    ASSERT_NE(w, nullptr);

    auto combo = dynamic_cast<Wt::WComboBox*>(w.get());
    ASSERT_NE(combo, nullptr);

    ASSERT_GE(combo->count(), 2);
    EXPECT_EQ(combo->itemText(0).toUTF8(), "Member");
    EXPECT_EQ(combo->itemText(1).toUTF8(), "Admin");
}

TEST_F(RegistrationWidgetTest, Update)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));
    auto model = std::make_unique<Wt::Auth::RegistrationModel>(
        AuthSession::auth(),
        authSession->users(),
        authSession->login()
    );
    model->addPasswordAuth(&AuthSession::passwordAuth());

    widget->setModel(std::move(model));

    EXPECT_NO_THROW(widget->update());

}

TEST_F(RegistrationWidgetTest, UpdateView)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));
    auto model = std::make_unique<Wt::Auth::RegistrationModel>(
        AuthSession::auth(),
        authSession->users(),
        authSession->login()
    );
    model->addPasswordAuth(&AuthSession::passwordAuth());
    widget->setModel(std::move(model));

    Wt::WFormModel m;
    EXPECT_NO_THROW(widget->updateView(&m)); 
}

TEST_F(RegistrationWidgetTest, Validate)
{
    
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));
    auto model = std::make_unique<Wt::Auth::RegistrationModel>(
        AuthSession::auth(),
        authSession->users(),
        authSession->login()
    );

    model->addPasswordAuth(&AuthSession::passwordAuth());
    widget->setModel(std::move(model));

    EXPECT_NO_THROW({
        bool ok = widget->validate();
        (void)ok; 
    });
}

TEST_F(RegistrationWidgetTest, DoRegister)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));

    auto model = std::make_unique<Wt::Auth::RegistrationModel>(
        AuthSession::auth(),
        authSession->users(),
        authSession->login()
    );
    model->addPasswordAuth(&AuthSession::passwordAuth());
    widget->setModel(std::move(model));

    EXPECT_NO_THROW(widget->doRegister());
    EXPECT_FALSE(authSession->login().loggedIn());
}
 
TEST_F(RegistrationWidgetTest, RegisterUserDetails)
{
    auto widget = app->root()->addWidget(
        std::make_unique<TestRegistrationWidget>(*authSession));
    auto model = std::make_unique<Wt::Auth::RegistrationModel>(
        AuthSession::auth(),
        authSession->users(),
        authSession->login()
    );
    model->addPasswordAuth(&AuthSession::passwordAuth());
    widget->setModel(std::move(model));

    Wt::Dbo::Transaction t(*authSession);
    Wt::Auth::User authUser = authSession->users().registerNew();
    authSession->users().setEmail(authUser, "sipderman@gmail.com");
    t.commit();   
 
    EXPECT_NO_THROW(widget->registerUserDetails(authUser));
}
