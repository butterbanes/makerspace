#include "userView.h"

// Include model headers FIRST - user.h must come first as it defines dbo_traits
#include "../../model/include/certification.h"
#include "../../model/include/user.h"

#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/Transaction.h>
#include <Wt/Dbo/ptr.h>
#include <Wt/WBreak.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

UserView::UserView(Wt::Dbo::ptr<User> user)
    : user_(user)
{
    addWidget(std::make_unique<Wt::WBreak>());

    displayCertifications();
}

void UserView::displayCertifications()
{
    // Create a section container with admin-section styling
    auto section = addWidget(std::make_unique<Wt::WContainerWidget>());
    section->addStyleClass("admin-section");
    section->addWidget(std::make_unique<Wt::WText>("<h4>My Certifications</h4>"));

    section->addWidget(std::make_unique<Wt::WBreak>());

    // Access the user's certifications within a transaction
    Wt::Dbo::Session* session = user_.session();
    if (!session) {
        section->addWidget(std::make_unique<Wt::WText>("<p class='text-muted'>Error: Unable to access database session.</p>"));
        return;
    }

    Wt::Dbo::Transaction t(*session);

    // Get certifications collection
    const auto& certs = user_->getCertifications();

    if (certs.size() == 0) {
        section->addWidget(std::make_unique<Wt::WText>("<p class='text-muted'>You have not completed any certifications yet.</p>"));
        t.commit();
        return;
    }

    // Create a table to display certifications using Wt::WTable
    auto table = section->addWidget(std::make_unique<Wt::WTable>());
    table->setHeaderCount(1);
    table->setStyleClass("Wt-table");
    table->elementAt(0, 0)->addWidget(std::make_unique<Wt::WText>("Machine Name"));
    table->elementAt(0, 1)->addWidget(std::make_unique<Wt::WText>("Certification Name"));

    int row = 1;
    for (const auto& cert : certs) {
        table->elementAt(row, 0)->addWidget(std::make_unique<Wt::WText>(cert->getMachineName()));
        table->elementAt(row, 1)->addWidget(std::make_unique<Wt::WText>(cert->getName()));
        row++;
    }

    t.commit();
}
