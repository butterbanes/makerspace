#ifndef ADMIN_VIEW_H
#define ADMIN_VIEW_H

#include <Wt/WContainerWidget.h>
#include <Wt/WDialog.h>

// Include user.h BEFORE Wt/Dbo/ptr.h to ensure dbo_traits specialization is seen first
#include "../../model/include/user.h"
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/ptr.h>

class Certification;
class Database;

class AdminView : public Wt::WContainerWidget {
public:
    AdminView() = delete;
    AdminView(Database* db, Wt::Dbo::ptr<User> currentUser);

private:
    Database* db_;
    Wt::Dbo::ptr<User> currentUser_;
    Wt::WDialog* certDialog_;

    void displayUsers();
    void displayCertifications();
    void createCertificationForm();
    void refreshView();
    void showCertificationDialog(const std::string& userId, const std::string& userName);
    void populateCertificationDialog(const std::string& userId);

    // Event handlers
    void onCreateCertification();
    void onDeleteCertification(const std::string& certId);
    void onAddCertToUser(const std::string& userId, const std::string& certId);
    void onRemoveCertFromUser(const std::string& userId, const std::string& certId);
};

#endif // ADMIN_VIEW_H
