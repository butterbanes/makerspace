#include "authWidget.h"
#include "../model/include/authSession.h"
#include "Makerspace.h"
#include "registrationWidget.h"

#include <Wt/Auth/PasswordService.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WPushButton.h>
#include <Wt/WTemplate.h>
#include <iostream>

using namespace Wt;

AuthWidget::AuthWidget(AuthSession& session, MakerSpace* app)
    : Wt::Auth::AuthWidget(
          AuthSession::auth(),
          session.users(),
          session.login())
    , session_(session)
    , app_(app)
{
    // Note: clangd may show a false positive error here, but this pattern
    // matches the official Wt examples and compiles correctly
    model()->addPasswordAuth(&AuthSession::passwordAuth());
    setRegistrationEnabled(false); // Disable inline registration - we'll use a separate page
    processEnvironment();

    session.login().changed().connect(this, &AuthWidget::onLogin);
}

void AuthWidget::createLoginView()
{
    // Call base class to set up the login view
    Wt::Auth::AuthWidget::createLoginView();

    // Get the current template text and add a register button section
    std::string templateText = this->templateText().toUTF8();

    // Check if we need to add a register button section
    if (templateText.find("${register-link}") == std::string::npos) {
        // Try to find where to insert the register button
        // Look for the login button in the template and add register button after it
        size_t loginPos = templateText.find("${login}");
        if (loginPos != std::string::npos) {
            // Insert register button placeholder after login button
            templateText.insert(loginPos + strlen("${login}"),
                " ${register-link}");
            setTemplateText(Wt::WString::fromUTF8(templateText));
        }
    }

    // Create and bind the register button
    auto registerButton = std::make_unique<Wt::WPushButton>("Register");
    registerButton->setLink(Wt::WLink(Wt::LinkType::InternalPath, "/register"));
    registerButton->setStyleClass("btn btn-secondary");
    registerButton->setMargin(10, Wt::Side::Left);
    bindWidget("register-link", std::move(registerButton));
}

std::unique_ptr<Wt::WWidget> AuthWidget::createRegistrationView(const Wt::Auth::Identity& id)
{
    auto registrationView = std::make_unique<RegistrationWidget>(session_, this);
    std::unique_ptr<Wt::Auth::RegistrationModel> model = createRegistrationModel();

    if (id.isValid()) {
        model->registerIdentified(id);
    }

    registrationView->setModel(std::move(model));
    return std::move(registrationView);
}

void AuthWidget::onLogin()
{
    if (session_.login().loggedIn() && app_) {
        auto user = session_.user();
        if (user) {
            app_->onUserLoggedIn(user);
        }
    } else {
        if (!session_.login().loggedIn()) {
            std::cerr << "[AuthWidget::onLogin] User not logged in" << std::endl;
        }
        if (!app_) {
            std::cerr << "[AuthWidget::onLogin] app_ is null" << std::endl;
        }
    }
}
