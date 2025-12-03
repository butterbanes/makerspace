#include "adminView.h"

#include "../../model/include/certification.h"
#include "../../model/include/database.h"

#include <Wt/Dbo/Transaction.h>
#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WDialog.h>
#include <Wt/WJavaScript.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>
#include <chrono>
#include <cstdlib>
#include <set>
#include <string>

AdminView::AdminView(Database* db, Wt::Dbo::ptr<User> currentUser)
    : db_(db)
    , currentUser_(currentUser)
    , certDialog_(nullptr)
{
    addWidget(std::make_unique<Wt::WBreak>());

    // Create certification management section
    createCertificationForm();

    addWidget(std::make_unique<Wt::WBreak>());
    addWidget(std::make_unique<Wt::WBreak>());

    // Display all certifications
    displayCertifications();

    addWidget(std::make_unique<Wt::WBreak>());
    addWidget(std::make_unique<Wt::WBreak>());

    // Display all users
    displayUsers();
}

void AdminView::createCertificationForm()
{
    auto formContainer = addWidget(std::make_unique<Wt::WContainerWidget>());
    formContainer->addStyleClass("admin-section");

    formContainer->addWidget(std::make_unique<Wt::WText>("<h4>Create New Certification</h4>"));

    // Certification Name field
    auto nameField = formContainer->addWidget(std::make_unique<Wt::WContainerWidget>());
    nameField->setStyleClass("cert-form-field");
    nameField->addWidget(std::make_unique<Wt::WText>("Certification Name:"));
    auto nameEdit = nameField->addWidget(std::make_unique<Wt::WLineEdit>());
    nameEdit->setPlaceholderText("e.g., 3D Printer Operator");
    nameEdit->setId("cert-name-input");
    nameEdit->setWidth(Wt::WLength(100, Wt::LengthUnit::Percentage));

    // Machine Name field
    auto machineField = formContainer->addWidget(std::make_unique<Wt::WContainerWidget>());
    machineField->setStyleClass("cert-form-field");
    machineField->addWidget(std::make_unique<Wt::WText>("Machine Name:"));
    auto machineEdit = machineField->addWidget(std::make_unique<Wt::WLineEdit>());
    machineEdit->setPlaceholderText("e.g., Ultimaker 3");
    machineEdit->setId("cert-machine-input");
    machineEdit->setWidth(Wt::WLength(100, Wt::LengthUnit::Percentage));

    // Create button
    auto createBtn = formContainer->addWidget(std::make_unique<Wt::WPushButton>("Create Certification"));
    createBtn->setStyleClass("btn btn-primary");
    createBtn->clicked().connect([this, nameEdit, machineEdit]() {
        std::string name = nameEdit->text().toUTF8();
        std::string machine = machineEdit->text().toUTF8();

        if (name.empty() || machine.empty()) {
            return; // TODO: Show error message
        }

        Wt::Dbo::Transaction t(db_->session());

        // Generate a unique ID automatically
        // Use timestamp-based ID for uniqueness: "cert-" + timestamp in milliseconds
        auto now = std::chrono::system_clock::now();
        auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch())
                             .count();
        std::string id = "cert-" + std::to_string(timestamp);

        // Ensure ID is unique (in case of collision, append a random suffix)
        while (db_->session().find<Certification>().where("id = ?").bind(id).resultValue()) {
            id = "cert-" + std::to_string(timestamp) + "-" + std::to_string(rand() % 10000);
        }

        // Create new certification
        auto cert = db_->session().add(std::make_unique<Certification>(id, name, machine));
        t.commit();

        // Clear form
        nameEdit->setText("");
        machineEdit->setText("");

        // Refresh view
        refreshView();
    });
}

void AdminView::displayCertifications()
{
    auto section = addWidget(std::make_unique<Wt::WContainerWidget>());
    section->addStyleClass("admin-section");
    section->addWidget(std::make_unique<Wt::WText>("<h4>All Certifications</h4>"));

    section->addWidget(std::make_unique<Wt::WBreak>());

    Wt::Dbo::Transaction t(db_->session());

    auto certs = db_->session().find<Certification>();

    if (certs.resultList().size() == 0) {
        auto noCerts = section->addWidget(std::make_unique<Wt::WText>("<p>No certifications available.</p>"));
        noCerts->setStyleClass("text-muted");
        t.commit();
        return;
    }

    // Create table
    auto table = section->addWidget(std::make_unique<Wt::WTable>());
    table->setHeaderCount(1);
    table->setStyleClass("Wt-table");
    table->elementAt(0, 0)->addWidget(std::make_unique<Wt::WText>("ID"));
    table->elementAt(0, 1)->addWidget(std::make_unique<Wt::WText>("Name"));
    table->elementAt(0, 2)->addWidget(std::make_unique<Wt::WText>("Machine Name"));
    table->elementAt(0, 3)->addWidget(std::make_unique<Wt::WText>("Actions"));

    int row = 1;
    for (const auto& cert : certs.resultList()) {
        table->elementAt(row, 0)->addWidget(std::make_unique<Wt::WText>(cert->getId()));
        table->elementAt(row, 1)->addWidget(std::make_unique<Wt::WText>(cert->getName()));
        table->elementAt(row, 2)->addWidget(std::make_unique<Wt::WText>(cert->getMachineName()));

        auto deleteBtn = table->elementAt(row, 3)->addWidget(std::make_unique<Wt::WPushButton>("Delete"));
        deleteBtn->setStyleClass("btn btn-danger btn-sm");
        deleteBtn->setMargin(0);
        std::string certId = cert->getId();
        deleteBtn->clicked().connect([this, certId]() {
            onDeleteCertification(certId);
        });

        row++;
    }

    t.commit();
}

void AdminView::displayUsers()
{
    auto section = addWidget(std::make_unique<Wt::WContainerWidget>());
    section->addStyleClass("admin-section");
    section->addWidget(std::make_unique<Wt::WText>("<h4>All Users</h4>"));

    section->addWidget(std::make_unique<Wt::WBreak>());

    Wt::Dbo::Transaction t(db_->session());

    auto users = db_->session().find<User>();

    if (users.resultList().size() == 0) {
        section->addWidget(std::make_unique<Wt::WText>("<p>No users found.</p>"));
        t.commit();
        return;
    }

    // Get all certifications for the dropdown
    auto allCerts = db_->session().find<Certification>();
    std::vector<Wt::Dbo::ptr<Certification>> certList;
    for (const auto& cert : allCerts.resultList()) {
        certList.push_back(cert);
    }

    // Create table for users
    auto table = section->addWidget(std::make_unique<Wt::WTable>());
    table->setHeaderCount(1);
    table->setStyleClass("Wt-table");
    table->elementAt(0, 0)->addWidget(std::make_unique<Wt::WText>("Name"));
    table->elementAt(0, 1)->addWidget(std::make_unique<Wt::WText>("Email"));
    table->elementAt(0, 2)->addWidget(std::make_unique<Wt::WText>("Role"));
    table->elementAt(0, 3)->addWidget(std::make_unique<Wt::WText>("Actions"));

    int row = 1;
    for (const auto& user : users.resultList()) {
        table->elementAt(row, 0)->addWidget(std::make_unique<Wt::WText>(user->getName()));
        table->elementAt(row, 1)->addWidget(std::make_unique<Wt::WText>(user->getEmail()));

        std::string roleStr = user->isAdmin() ? "Admin" : "Member";
        std::string roleClass = user->isAdmin() ? "role-badge role-admin" : "role-badge role-member";
        auto roleText = table->elementAt(row, 2)->addWidget(std::make_unique<Wt::WText>(roleStr));
        roleText->setStyleClass(roleClass);

        // Manage Certifications button
        auto manageBtn = table->elementAt(row, 3)->addWidget(std::make_unique<Wt::WPushButton>("Manage Certifications"));
        manageBtn->setStyleClass("btn btn-primary btn-sm");
        manageBtn->setMargin(0);
        std::string userId = user->getId();
        std::string userName = user->getName();
        manageBtn->clicked().connect([this, userId, userName]() {
            showCertificationDialog(userId, userName);
        });

        row++;
    }

    t.commit();
}

void AdminView::onCreateCertification()
{
    // Handled inline in createCertificationForm
}

void AdminView::onDeleteCertification(const std::string& certId)
{
    Wt::Dbo::Transaction t(db_->session());

    auto cert = db_->session().find<Certification>().where("id = ?").bind(certId).resultValue();
    if (cert) {
        cert.remove();
    }

    t.commit();
    refreshView();
}

void AdminView::onAddCertToUser(const std::string& userId, const std::string& certId)
{
    Wt::Dbo::Transaction t(db_->session());

    auto user = db_->session().find<User>().where("id = ?").bind(userId).resultValue();
    auto cert = db_->session().find<Certification>().where("id = ?").bind(certId).resultValue();

    if (user && cert) {
        if (!user->hasCertification(certId)) {
            user.modify()->addCertification(cert);
        }
    }

    t.commit();

    // Only refresh main view if dialog is not open
    if (!certDialog_) {
        refreshView();
    }
}

void AdminView::onRemoveCertFromUser(const std::string& userId, const std::string& certId)
{
    Wt::Dbo::Transaction t(db_->session());

    auto user = db_->session().find<User>().where("id = ?").bind(userId).resultValue();

    if (user) {
        user.modify()->removeCertification(certId);
    }

    t.commit();

    // Only refresh main view if dialog is not open
    if (!certDialog_) {
        refreshView();
    }
}

void AdminView::showCertificationDialog(const std::string& userId, const std::string& userName)
{
    // Close existing dialog if open
    if (certDialog_) {
        certDialog_->accept();
        certDialog_ = nullptr;
    }

    // Create new dialog
    certDialog_ = addChild(std::make_unique<Wt::WDialog>("Manage Certifications: " + userName));
    certDialog_->setModal(true);
    certDialog_->setResizable(true);
    certDialog_->setMinimumSize(Wt::WLength(600), Wt::WLength(500));
    certDialog_->addStyleClass("cert-management-dialog");
    certDialog_->contents()->setStyleClass("cert-dialog-content");

    // Populate dialog content
    populateCertificationDialog(userId);

    // Close button
    auto closeBtn = certDialog_->footer()->addWidget(std::make_unique<Wt::WPushButton>("Close"));
    closeBtn->setStyleClass("btn btn-secondary");
    closeBtn->clicked().connect(certDialog_, &Wt::WDialog::accept);

    // Handle dialog close
    certDialog_->finished().connect([this, userId](Wt::DialogCode code) {
        if (certDialog_) {
            removeChild(certDialog_);
            certDialog_ = nullptr;
            // Refresh the view to show updated certifications
            refreshView();
        }
    });

    // Show dialog first
    certDialog_->show();

    // Use JavaScript to apply styles directly to ensure they take effect
    // Delay slightly to ensure DOM is ready
    std::string js = "setTimeout(function() {"
                     "var dialog = "
        + certDialog_->jsRef() + ";"
                                 "if (dialog) {"
                                 "dialog.style.backgroundColor = '#ffffff';"
                                 "dialog.style.opacity = '1';"
                                 "dialog.style.border = '3px solid #667eea';"
                                 "dialog.style.boxShadow = '0 15px 60px rgba(0, 0, 0, 0.5)';"
                                 "dialog.style.zIndex = '10000';"
                                 "var titleBar = dialog.querySelector('.Wt-dialog-title');"
                                 "if (titleBar) {"
                                 "titleBar.style.background = 'linear-gradient(135deg, #667eea 0%, #764ba2 100%)';"
                                 "titleBar.style.color = '#ffffff';"
                                 "titleBar.style.opacity = '1';"
                                 "titleBar.style.borderBottom = '3px solid #5568d3';"
                                 "}"
                                 "var body = dialog.querySelector('.Wt-dialog-body');"
                                 "if (body) {"
                                 "body.style.backgroundColor = '#ffffff';"
                                 "body.style.opacity = '1';"
                                 "}"
                                 "var footer = dialog.querySelector('.Wt-dialog-footer');"
                                 "if (footer) {"
                                 "footer.style.backgroundColor = '#f8f9fa';"
                                 "footer.style.opacity = '1';"
                                 "footer.style.borderTop = '3px solid #dee2e6';"
                                 "}"
                                 "var backdrop = document.querySelector('.Wt-dialog-backdrop');"
                                 "if (backdrop) {"
                                 "backdrop.style.backgroundColor = 'rgba(0, 0, 0, 0.75)';"
                                 "backdrop.style.opacity = '1';"
                                 "backdrop.style.zIndex = '9999';"
                                 "}"
                                 "}"
                                 "}, 100);";

    Wt::WApplication::instance()->doJavaScript(js);
}

void AdminView::populateCertificationDialog(const std::string& userId)
{
    // Clear existing dialog content before repopulating
    certDialog_->contents()->clear();

    Wt::Dbo::Transaction t(db_->session());

    auto user = db_->session().find<User>().where("id = ?").bind(userId).resultValue();
    if (!user) {
        certDialog_->contents()->addWidget(std::make_unique<Wt::WText>("<p>Error: User not found.</p>"));
        t.commit();
        return;
    }

    // Get all certifications
    auto allCerts = db_->session().find<Certification>();
    std::vector<Wt::Dbo::ptr<Certification>> certList;
    for (const auto& cert : allCerts.resultList()) {
        certList.push_back(cert);
    }

    // Get user's current certifications
    const auto& userCerts = user->getCertifications();
    std::set<std::string> userCertIds;
    for (const auto& cert : userCerts) {
        userCertIds.insert(cert->getId());
    }

    // Section: Current Certifications
    auto currentSection = certDialog_->contents()->addWidget(std::make_unique<Wt::WContainerWidget>());
    currentSection->setStyleClass("cert-dialog-section");
    currentSection->addWidget(std::make_unique<Wt::WText>("<h4>Current Certifications</h4>"));

    if (userCerts.size() == 0) {
        currentSection->addWidget(std::make_unique<Wt::WText>("<p class='text-muted'>No certifications assigned.</p>"));
    } else {
        auto certListContainer = currentSection->addWidget(std::make_unique<Wt::WContainerWidget>());
        certListContainer->setStyleClass("cert-list-container");

        for (const auto& cert : userCerts) {
            auto certItem = certListContainer->addWidget(std::make_unique<Wt::WContainerWidget>());
            certItem->setStyleClass("cert-dialog-item");

            auto certInfo = certItem->addWidget(std::make_unique<Wt::WText>(
                "<strong>" + cert->getName() + "</strong> - " + cert->getMachineName()));
            certInfo->setStyleClass("cert-info");

            auto removeBtn = certItem->addWidget(std::make_unique<Wt::WPushButton>("Remove"));
            removeBtn->setStyleClass("btn btn-danger btn-sm");
            removeBtn->setMargin(10, Wt::Side::Left);
            std::string certId = cert->getId();
            removeBtn->clicked().connect([this, userId, certId]() {
                onRemoveCertFromUser(userId, certId);
                populateCertificationDialog(userId); // Refresh dialog
            });
        }
    }

    currentSection->addWidget(std::make_unique<Wt::WBreak>());
    currentSection->addWidget(std::make_unique<Wt::WBreak>());

    // Section: Add New Certification
    auto addSection = certDialog_->contents()->addWidget(std::make_unique<Wt::WContainerWidget>());
    addSection->setStyleClass("cert-dialog-section");
    addSection->addWidget(std::make_unique<Wt::WText>("<h4>Add Certification</h4>"));

    if (certList.size() == 0) {
        addSection->addWidget(std::make_unique<Wt::WText>("<p class='text-muted'>No certifications available to add.</p>"));
    } else {
        // Filter out certifications user already has
        std::vector<Wt::Dbo::ptr<Certification>> availableCerts;
        for (const auto& cert : certList) {
            if (userCertIds.find(cert->getId()) == userCertIds.end()) {
                availableCerts.push_back(cert);
            }
        }

        if (availableCerts.size() == 0) {
            addSection->addWidget(std::make_unique<Wt::WText>("<p class='text-muted'>User has all available certifications.</p>"));
        } else {
            auto addContainer = addSection->addWidget(std::make_unique<Wt::WContainerWidget>());
            addContainer->setStyleClass("add-cert-container");

            auto certCombo = addContainer->addWidget(std::make_unique<Wt::WComboBox>());
            certCombo->addItem("Select certification...");
            certCombo->setStyleClass("cert-combo");
            for (const auto& cert : availableCerts) {
                certCombo->addItem(cert->getName() + " - " + cert->getMachineName());
            }

            auto addBtn = addContainer->addWidget(std::make_unique<Wt::WPushButton>("Add"));
            addBtn->setStyleClass("btn btn-success btn-sm");
            addBtn->setMargin(10, Wt::Side::Left);
            addBtn->clicked().connect([this, userId, certCombo, availableCerts]() {
                int index = certCombo->currentIndex();
                if (index > 0 && index <= static_cast<int>(availableCerts.size())) { // Skip "Select certification..." option and validate bounds
                    std::string certId = availableCerts[index - 1]->getId();
                    onAddCertToUser(userId, certId);
                    // Note: Don't access certCombo after this - populateCertificationDialog will delete it
                    populateCertificationDialog(userId); // Refresh dialog (this clears contents and rebuilds)
                }
            });
        }
    }

    t.commit();
}

void AdminView::refreshView()
{
    // Clear and rebuild the view
    clear();

    addWidget(std::make_unique<Wt::WBreak>());
    createCertificationForm();
    addWidget(std::make_unique<Wt::WBreak>());
    addWidget(std::make_unique<Wt::WBreak>());
    displayCertifications();
    addWidget(std::make_unique<Wt::WBreak>());
    addWidget(std::make_unique<Wt::WBreak>());
    displayUsers();
}
