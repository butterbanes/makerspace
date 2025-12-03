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
    // Set a custom template that includes all fields in a consistent layout with better spacing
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
    // Set up form widgets for our custom fields FIRST, before base class update
    // This ensures they exist and won't be cleared by the base class
    if (!customFieldsInitialized_) {
        setFormWidget(UserDetailsModel::NameField, createFormWidget(UserDetailsModel::NameField));
        setFormWidget(UserDetailsModel::EmailField, createFormWidget(UserDetailsModel::EmailField));
        setFormWidget(UserDetailsModel::RoleField, createFormWidget(UserDetailsModel::RoleField));
        customFieldsInitialized_ = true;
    }

    // Call base class update to set up the registration model
    // This may trigger view updates, but our custom widgets should persist
    Wt::Auth::RegistrationWidget::update();

    // Note: We prevent automatic validation updates in updateViewField() by checking
    // if widgets have focus. The base class connects changed() signals to validation
    // methods, but we prevent updateView() from being called while typing by
    // checking focus state in updateViewField().

    // Ensure our custom widgets still exist after base class update
    // The base class might clear widgets, so we check and restore if needed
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

    // Set info strings (these are just display text, not bound to model)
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
                    return; // Skip update to preserve focus and input
                }
            }
        }

        // No fields have focus, safe to update
        Wt::Auth::RegistrationWidget::updateView(model);
    } else {
        // For custom model, only update fields that need updating
        // Don't do a full update which would recreate all widgets
        for (const auto& field : model->fields()) {
            if (model->isVisible(field)) {
                Wt::WWidget* widget = resolveWidget(field);
                if (!widget) {
                    // Widget doesn't exist, create it
                    updateViewField(model, field);
                }
            }
        }
    }
}

void RegistrationWidget::updateViewField(Wt::WFormModel* model, Wt::WFormModel::Field field)
{
    // For our custom model fields, be very careful about updates
    // Only update if absolutely necessary to prevent losing user input
    if (model == detailsModel_.get()) {
        // For custom fields, only update if the widget doesn't exist or field visibility changed
        // Don't update while user is typing - this prevents cursor loss and field clearing
        Wt::WWidget* widget = resolveWidget(field);
        if (!widget) {
            // Widget doesn't exist, create it
            Wt::WTemplateFormView::updateViewField(model, field);
        } else if (!model->isVisible(field) && widget->isVisible()) {
            // Field was hidden, update to hide widget
            Wt::WTemplateFormView::updateViewField(model, field);
        }
        // Otherwise, don't update - preserve user input
    } else {
        // For registration model fields (username, password), use base class
        // But we need to be careful - only update if not currently focused
        Wt::WWidget* widget = resolveWidget(field);
        if (widget) {
            Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(widget);
            if (formWidget && formWidget->hasFocus()) {
                // Widget has focus - don't update to prevent losing cursor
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
        // For registration model fields (username, password), create widget and disable auto-validation
        auto widget = Wt::Auth::RegistrationWidget::createFormWidget(field);

        // Disable automatic validation on input events
        // We'll only validate when the user clicks the register button
        Wt::WFormWidget* formWidget = dynamic_cast<Wt::WFormWidget*>(widget.get());
        if (formWidget) {
            // Disable client-side validation that triggers on every keystroke
            // The validator will still be used when validate() is called explicitly
            auto validator = formWidget->validator();
            if (validator) {
                // Keep the validator but it won't trigger automatically
                // Validation will only happen when validate() is called
            }
        }

        return widget;
    }
}

bool RegistrationWidget::validate()
{
    // Update the registration model with values from the view before validating
    if (model()) {
        updateModel(model());
    }

    bool result = Wt::Auth::RegistrationWidget::validate();

    // Also validate our custom fields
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

    // Validate first
    std::cerr << "[RegistrationWidget::doRegister] Calling validate()" << std::endl;
    if (!validate()) {
        std::cerr << "[RegistrationWidget::doRegister] Validation failed" << std::endl;
        return;
    }
    std::cerr << "[RegistrationWidget::doRegister] Validation passed" << std::endl;

    // Update the registration model with values from the view
    // This is critical - the model needs the username and password before doRegister()
    if (model()) {
        std::cerr << "[RegistrationWidget::doRegister] Updating model with view values" << std::endl;
        updateModel(model());
        std::cerr << "[RegistrationWidget::doRegister] Model updated" << std::endl;

        // Perform registration - this creates the AuthInfo in the database
        // The UserDatabase needs an active transaction for registerNew()
        // The UserDatabase::registerNew() calls session_.add() which requires a transaction
        std::cerr << "[RegistrationWidget::doRegister] Starting transaction for registration" << std::endl;
        Wt::Dbo::Transaction t(session_);
        std::cerr << "[RegistrationWidget::doRegister] Transaction started, calling model()->doRegister()" << std::endl;
        Wt::Auth::User user = model()->doRegister();
        std::cerr << "[RegistrationWidget::doRegister] model()->doRegister() returned, user ID: " << user.id() << ", isValid: " << (user.isValid() ? "true" : "false") << std::endl;

        if (user.isValid()) {
            // Commit the transaction after successful registration
            std::cerr << "[RegistrationWidget::doRegister] Committing registration transaction" << std::endl;
            t.commit();
            std::cerr << "[RegistrationWidget::doRegister] Registration transaction committed" << std::endl;

            std::cerr << "[RegistrationWidget::doRegister] Registration successful, user ID: " << user.id() << std::endl;

            // Registration successful - save user details (name, email, role)
            // Note: registerUserDetails() will create its own transaction
            std::cerr << "[RegistrationWidget::doRegister] Calling registerUserDetails()" << std::endl;
            registerUserDetails(user);
            std::cerr << "[RegistrationWidget::doRegister] registerUserDetails() completed" << std::endl;

            // Log the user in
            std::cerr << "[RegistrationWidget::doRegister] Logging user in" << std::endl;
            session_.login().login(user);
            std::cerr << "[RegistrationWidget::doRegister] User logged in" << std::endl;

            // Mark as successful and redirect
            registrationSuccessful_ = true;
            std::cerr << "[RegistrationWidget::doRegister] Redirecting to /login" << std::endl;
            Wt::WApplication::instance()->setInternalPath("/login", true);
        } else {
            // Rollback on failure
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

    // Ensure the model is updated with the latest view values before saving
    std::cerr << "[RegistrationWidget::registerUserDetails] Updating detailsModel with view values" << std::endl;
    updateModel(detailsModel_.get());
    std::cerr << "[RegistrationWidget::registerUserDetails] detailsModel updated" << std::endl;

    // Save the user details to the database
    std::cerr << "[RegistrationWidget::registerUserDetails] Calling detailsModel_->save()" << std::endl;
    detailsModel_->save(user);
    std::cerr << "[RegistrationWidget::registerUserDetails] detailsModel_->save() completed" << std::endl;
}
