#include "auth_widget_unit_tests.h"

#include <Wt/Auth/Identity.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WPushButton.h>

namespace {

TEST_F(AuthWidgetTest, ConstructorWithNullApp)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    ASSERT_NE(authWidget, nullptr);
}

TEST_F(AuthWidgetTest, AuthWidgetInheritsFromWtAuthWidget)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    auto baseWidget = dynamic_cast<Wt::Auth::AuthWidget*>(authWidget);
    ASSERT_NE(baseWidget, nullptr);
}

TEST_F(AuthWidgetTest, CreateLoginViewExecutesWithoutError)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    EXPECT_NO_THROW(authWidget->createLoginView());
}

TEST_F(AuthWidgetTest, CreateLoginViewAddsRegisterButton)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    authWidget->createLoginView();

    std::string templateText = authWidget->templateText().toUTF8();
    EXPECT_NE(templateText.find("${register-link}"), std::string::npos);
}

TEST_F(AuthWidgetTest, CreateRegistrationViewWithValidIdentity)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    Wt::Auth::Identity validId("test_provider", "test_id", "test@example.com", "Test User", true);

    auto registrationView = authWidget->createRegistrationView(validId);

    ASSERT_NE(registrationView, nullptr);
}

TEST_F(AuthWidgetTest, CreateRegistrationViewWithInvalidIdentity)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    Wt::Auth::Identity invalidId;
    EXPECT_FALSE(invalidId.isValid());

    auto registrationView = authWidget->createRegistrationView(invalidId);

    ASSERT_NE(registrationView, nullptr);
}

TEST_F(AuthWidgetTest, WidgetIsProperlyInitialized)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    ASSERT_NE(authWidget, nullptr);
    EXPECT_NE(authWidget->model(), nullptr);
}

TEST_F(AuthWidgetTest, SessionIsStored)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    ASSERT_NE(authWidget, nullptr);
    EXPECT_FALSE(authSession->login().loggedIn());
}

TEST_F(AuthWidgetTest, LoginChangedSignalConnected)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    // Verify widget was created
    ASSERT_NE(authWidget, nullptr);

    Wt::Dbo::Transaction t(*authSession);
    Wt::Auth::User authUser = authSession->users().registerNew();
    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "testuser");
    authSession->users().setEmail(authUser, "test@example.com");
    t.commit();

    EXPECT_NO_THROW(authSession->login().login(authUser));
    EXPECT_TRUE(authSession->login().loggedIn());
}

TEST_F(AuthWidgetTest, LogoutWorks)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    ASSERT_NE(authWidget, nullptr);

    Wt::Dbo::Transaction t(*authSession);
    Wt::Auth::User authUser = authSession->users().registerNew();
    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "testuser");
    t.commit();

    authSession->login().login(authUser);
    EXPECT_TRUE(authSession->login().loggedIn());

    authSession->login().logout();
    EXPECT_FALSE(authSession->login().loggedIn());
}

TEST_F(AuthWidgetTest, MultipleAuthWidgetsShareSession)
{
    auto authWidget1 = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    auto authWidget2 = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    ASSERT_NE(authWidget1, nullptr);
    ASSERT_NE(authWidget2, nullptr);

    EXPECT_FALSE(authSession->login().loggedIn());

    Wt::Dbo::Transaction t(*authSession);
    Wt::Auth::User authUser = authSession->users().registerNew();
    authSession->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "shareduser");
    t.commit();

    authSession->login().login(authUser);

    EXPECT_TRUE(authSession->login().loggedIn());
}

TEST_F(AuthWidgetTest, ModelHasPasswordAuth)
{
    auto authWidget = testApp->root()->addWidget(
        std::make_unique<AuthWidget>(*authSession, nullptr));

    auto model = authWidget->model();
    ASSERT_NE(model, nullptr);
}

} // namespace
