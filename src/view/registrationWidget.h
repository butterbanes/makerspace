#ifndef REGISTRATION_WIDGET_H
#define REGISTRATION_WIDGET_H

#include "userDetailsModel.h"
#include <Wt/Auth/RegistrationWidget.h>

class AuthSession;

class RegistrationWidget : public Wt::Auth::RegistrationWidget {
public:
    RegistrationWidget(AuthSession& session, Wt::Auth::AuthWidget* authWidget);

    std::unique_ptr<Wt::WWidget> createFormWidget(Wt::WFormModel::Field field) override;
    void update() override;
    void updateView(Wt::WFormModel* model) override;
    void updateViewField(Wt::WFormModel* model, Wt::WFormModel::Field field) override;

protected:
    bool validate() override;
    void doRegister() override;
    void registerUserDetails(Wt::Auth::User& user) override;

private:
    AuthSession& session_;
    std::unique_ptr<UserDetailsModel> detailsModel_;
    bool customFieldsInitialized_;
    bool registrationSuccessful_;
};

#endif // REGISTRATION_WIDGET_H
