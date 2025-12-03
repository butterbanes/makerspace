#include "registrationWidget.h"
#include "../model/include/authSession.h"
#include "userDetailsModel.h"

#include <Wt/Auth/RegistrationModel.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WFormWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WText.h>
#include <iostream>

RegistrationWidget::RegistrationWidget(AuthSession& session, Wt::Auth::AuthWidget* authWidget)
    : Wt::Auth::RegistrationWidget(authWidget)
    , session_(session)
    , customFieldsInitialized_(false)
    , registrationSuccessful_(false)
{
    setTemplateText(
        "<div class=\"Wt-form Wt-auth-registration\">"
        "<h2>Registration</h2>"
        "<p>Please complete the following information to register.</p>"
        "<div class=\"Wt-fields\">"
        "${<if:user-name>}"
        "<div class=\"Wt-form-group\">"
        "<label for=\"${id:user-name}\">${user-name-label} <span class=\"Wt-info\">${user-name-info}</span></label>"
        "${user-name}"
        "</div>"
        "${</if:user-name>}"
        "${<if:choose-password>}"
        "<div class=\"Wt-form-group\">"
        "<label for=\"${id:choose-password}\">Choose Password: <span class=\"Wt-info\">${choose-password-info}</span></label>"
        "${choose-password}"
        "</div>"
        "<div class=\"Wt-form-group\">"
        "<label for=\"${id:repeat-password}\">Repeat Password: <span class=\"Wt-info\">${repeat-password-info}</span></label>"
        "${repeat-password}"
        "</div>"
        "${</if:choose-password>}"
        "<div class=\"Wt-form-group\">"
        "<label for=\"${id:name}\">Name: <span class=\"Wt-info\">${name-info}</span></label>"
        "${name}"
        "</div>"
        "<div class=\"Wt-form-group\">"
        "<label for=\"${id:email}\">Email Address: <span class=\"Wt-info\">${email-info}</span></label>"
        "${email}"
        "</div>"
        "<div class=\"Wt-form-group\">"
        "<label for=\"${id:role}\">Role: <span class=\"Wt-info\">${role-info}</span></label>"
        "${role}"
        "</div>"
        "</div>"
        "<div class=\"Wt-buttons\">"
        "${ok-button} ${cancel-button}"
        "</div>"
        "</div>");

    detailsModel_ = std::make_unique<UserDetailsModel>(session_);
}

void RegistrationWidget::update()
{
    if (!customFieldsInitialized_) {
        setFormWidget(UserDetailsModel::NameField, createFormWidget(UserDetailsModel::NameField));
        setFormWidget(UserDetailsModel::EmailField, createFormWidget(UserDetailsModel::EmailField));
        setFormWidget(UserDetailsModel::RoleField, createFormWidget(UserDetailsModel::RoleField));
        customFieldsInitialized_ = true;
    }

    Wt::Auth::RegistrationWidget::update();

    if (customFieldsInitialized_) {
        if (!resolveWidget(UserDetailsModel::NameField)) {
            setFormWidget(UserDetailsModel::NameField, createFormWidget(UserDetailsModel::NameField));
        }
        if (!resolveWidget(UserDetailsModel::EmailField)) {
            setFormWidget(UserDetailsModel::EmailField, createFormWidget(UserDetailsModel::EmailField));
        }
        if (!resolveWidget(UserDetailsModel::RoleField)) {
            setFormWidget(UserDetailsModel::RoleField, createFormWidget(UserDetailsModel::RoleField));
        }
    }

    bindString("name-info", "Enter your full name");
    bindString("email-info", "Enter your email address");
    bindString("role-info", "Select your role (Member or Admin)");
}

void RegistrationWidget::updateView(Wt::WFormModel* model)
{
    if (model != detailsModel_.get()) {
        if (this->model()) {
            Wt::WWidget* userNameWidget = resolveWidget("user-name");
            if (userNameWidget) {
                Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(userNameWidget);
                if (formWidget && formWidget->hasFocus()) {
                    return;
                }
            }

            Wt::WWidget* passwordWidget = resolveWidget("choose-password");
            if (passwordWidget) {
                Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(passwordWidget);
                if (formWidget && formWidget->hasFocus()) {
                    return;
                }
            }

            Wt::WWidget* repeatPasswordWidget = resolveWidget("repeat-password");
            if (repeatPasswordWidget) {
                Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(repeatPasswordWidget);
                if (formWidget && formWidget->hasFocus()) {
                    return;
                }
            }
        }

        Wt::Auth::RegistrationWidget::updateView(model);
    } else {
        for (const auto& field : model->fields()) {
            if (model->isVisible(field)) {
                Wt::WWidget* widget = resolveWidget(field);
                if (!widget) {
                    updateViewField(model, field);
                }
            }
        }
    }
}

void RegistrationWidget::updateViewField(Wt::WFormModel* model, Wt::WFormModel::Field field)
{
    if (model == detailsModel_.get()) {
        Wt::WWidget* widget = resolveWidget(field);
        if (!widget) {
            Wt::WTemplateFormView::updateViewField(model, field);
        } else if (!model->isVisible(field) && widget->isVisible()) {
            Wt::WTemplateFormView::updateViewField(model, field);
        }
    } else {
        Wt::WWidget* widget = resolveWidget(field);
        if (widget) {
            Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(widget);
            if (formWidget && formWidget->hasFocus()) {
                return;
            }
        }
        Wt::Auth::RegistrationWidget::updateViewField(model, field);
    }
}

std::unique_ptr<Wt::WWidget> RegistrationWidget::createFormWidget(Wt::WFormModel::Field field)
{
    if (field == UserDetailsModel::NameField) {
        auto edit = std::make_unique<Wt::WLineEdit>();
        edit->setPlaceholderText("Enter your full name");
        edit->setStyleClass("Wt-lineedit");
        return edit;
    } else if (field == UserDetailsModel::EmailField) {
        auto edit = std::make_unique<Wt::WLineEdit>();
        edit->setPlaceholderText("Enter your email address");
        edit->setStyleClass("Wt-lineedit");
        return edit;
    } else if (field == UserDetailsModel::RoleField) {
        auto combo = std::make_unique<Wt::WComboBox>();
        combo->addItem("Member");
        combo->addItem("Admin");
        combo->setCurrentIndex(0); // Default to Member
        combo->setStyleClass("Wt-combobox");
        return combo;
    } else {
        auto widget = Wt::Auth::RegistrationWidget::createFormWidget(field);

        Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(widget.get());
        if (formWidget) {
            auto validator = formWidget->validator();
            if (validator) {
            }
        }

        return widget;
    }
}

bool RegistrationWidget::validate()
{
    if (model()) {
        updateModel(model());
    }

    bool result = Wt::Auth::RegistrationWidget::validate();

    updateModel(detailsModel_.get());
    if (!detailsModel_->validate()) {
        result = false;
    }
    updateView(detailsModel_.get());

    return result;
}

void RegistrationWidget::doRegister()
{
    std::cerr << "[RegistrationWidget::doRegister] Starting registration process" << std::endl;

    std::cerr << "[RegistrationWidget::doRegister] Calling validate()" << std::endl;
    if (!validate()) {
        std::cerr << "[RegistrationWidget::doRegister] Validation failed" << std::endl;
        return;
    }
    std::cerr << "[RegistrationWidget::doRegister] Validation passed" << std::endl;

    if (model()) {
        std::cerr << "[RegistrationWidget::doRegister] Updating model with view values" << std::endl;
        updateModel(model());
        std::cerr << "[RegistrationWidget::doRegister] Model updated" << std::endl;

        std::cerr << "[RegistrationWidget::doRegister] Starting transaction for registration" << std::endl;
        Wt::Dbo::Transaction t(session_);
        std::cerr << "[RegistrationWidget::doRegister] Transaction started, calling model()->doRegister()" << std::endl;
        Wt::Auth::User user = model()->doRegister();
        std::cerr << "[RegistrationWidget::doRegister] model()->doRegister() returned, user ID: " << user.id() << ", isValid: " << (user.isValid() ? "true" : "false") << std::endl;

        if (user.isValid()) {
            std::cerr << "[RegistrationWidget::doRegister] Committing registration transaction" << std::endl;
            t.commit();
            std::cerr << "[RegistrationWidget::doRegister] Registration transaction committed" << std::endl;

            std::cerr << "[RegistrationWidget::doRegister] Registration successful, user ID: " << user.id() << std::endl;

            std::cerr << "[RegistrationWidget::doRegister] Calling registerUserDetails()" << std::endl;
            registerUserDetails(user);
            std::cerr << "[RegistrationWidget::doRegister] registerUserDetails() completed" << std::endl;

            std::cerr << "[RegistrationWidget::doRegister] Logging user in" << std::endl;
            session_.login().login(user);
            std::cerr << "[RegistrationWidget::doRegister] User logged in" << std::endl;

            registrationSuccessful_ = true;
            std::cerr << "[RegistrationWidget::doRegister] Redirecting to /login" << std::endl;
            Wt::WApplication::instance()->setInternalPath("/login", true);
        } else {
            std::cerr << "[RegistrationWidget::doRegister] Registration failed: user is not valid, rolling back transaction" << std::endl;
            t.rollback();
        }
    } else {
        std::cerr << "[RegistrationWidget::doRegister] Registration failed: model is null" << std::endl;
    }

    std::cerr << "[RegistrationWidget::doRegister] Registration process completed" << std::endl;
}

void RegistrationWidget::registerUserDetails(Wt::Auth::User& user)
{
    std::cerr << "[RegistrationWidget::registerUserDetails] Starting, user ID: " << user.id() << std::endl;

    std::cerr << "[RegistrationWidget::registerUserDetails] Updating detailsModel with view values" << std::endl;
    updateModel(detailsModel_.get());
    std::cerr << "[RegistrationWidget::registerUserDetails] detailsModel updated" << std::endl;

    std::cerr << "[RegistrationWidget::registerUserDetails] Calling detailsModel_->save()" << std::endl;
    detailsModel_->save(user);
    std::cerr << "[RegistrationWidget::registerUserDetails] detailsModel_->save() completed" << std::endl;
}
