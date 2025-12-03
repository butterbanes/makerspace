#include <Wt/Dbo/Session.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WString.h>
#include <Wt/WText.h>
#include <string>

#include "../model/include/authSession.h"
#include "../model/include/database.h"
#include "../model/include/user.h"
#include "view/adminView.h"
#include "view/userView.h"

#ifndef MS_H
#define MS_H

class MakerSpace : public Wt::WApplication {
public:
    MakerSpace() = delete;
    MakerSpace(const Wt::WEnvironment& env);
    void headerContainer();
    void footerContainer();
    void showAuthenticationView();
    void showRegistrationView();
    void showAdminView();
    void showUserView();
    void onUserLoggedIn(Wt::Dbo::ptr<User> user);
    void logout();
    void handleInternalPath(const std::string& path);

    Wt::WContainerWidget* content;
    std::string webName;
    Database* db;
    AuthSession* authSession_;
    Wt::Dbo::ptr<User> currentUser_;

private:
    void initializeDatabase();
    void initializeAuth();
};

#endif
