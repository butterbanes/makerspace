#ifndef AUTH_WIDGET_H
#define AUTH_WIDGET_H

#include <Wt/Auth/AuthWidget.h>

#include "../model/include/authSession.h"
#include "Makerspace.h"

class AuthWidget : public Wt::Auth::AuthWidget {
public:
    AuthWidget(AuthSession& session, MakerSpace* app);

    void createLoginView() override;
    std::unique_ptr<Wt::WWidget> createRegistrationView(const Wt::Auth::Identity& id) override;

private:
    AuthSession& session_;
    MakerSpace* app_;
    void onLogin();
};

#endif // AUTH_WIDGET_H
