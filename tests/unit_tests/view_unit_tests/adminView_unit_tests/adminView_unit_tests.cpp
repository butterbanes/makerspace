#include <gtest/gtest.h>

#define private public
#include "../../../../src/view/view/adminView.h"
#undef private

#include "../../../../src/model/include/database.h"
#include "../../../../src/model/include/user.h"
#include "../../../../src/model/include/certification.h"

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WEnvironment.h>
#include <Wt/WText.h>
#include <Wt/WPushButton.h>
#include <Wt/WLineEdit.h>
#include <Wt/WComboBox.h>
#include <Wt/Dbo/Transaction.h>

#include <algorithm>
#include <string>

using namespace Wt;

class TestApp: public WApplication 
{
    public: 
        TestApp(const WEnvironment& env, Database* db, Dbo::ptr<User> currentUser)
            : WApplication(env), db_(db), currentUser_(currentUser)
        {
            view_ = root()->addWidget(std::make_unique<AdminView>(db_, currentUser_));

        }

        AdminView* view() const { return view_; }

    private:
	Database* db_;
	Dbo::ptr<User> currentUser_;
	AdminView* view_ {nullptr};
};

class AdminViewTest : public ::testing::Test
{
    protected:
        void SetUp() override
        {
            env = std::make_unique<Wt::Test::WTestEnvironment>();

	    db = std::make_unique<Database>(":memory:");
            db->createTables();

            Dbo::ptr<User> currentUser;
            app = std::make_unique<TestApp>(*env, db.get(), currentUser);
            view = app->view();
        }
        
        void TearDown() override
        {
            app.reset();
            db.reset();
            env.reset();
            view = nullptr;
        }

        std::unique_ptr<Wt::Test::WTestEnvironment> env;
	std::unique_ptr<Database> db;
	std::unique_ptr<TestApp> app;
        Wt::Dbo::ptr<User> user;
	Wt::Dbo::ptr<Certification> cert;
	AdminView* view {nullptr};
};

TEST_F(AdminViewTest, Constructor)
{
    ASSERT_NE(view, nullptr);
}

TEST_F(AdminViewTest, DisplayUsers)
{
    view->clear();
    EXPECT_NO_THROW(view->displayUsers());
}

TEST_F(AdminViewTest, DisplayCertifications)
{
    view->clear();
    EXPECT_NO_THROW(view->displayCertifications());
}

TEST_F(AdminViewTest, CreateCertificationForm)
{
    view->clear();
    EXPECT_NO_THROW(view->createCertificationForm());
}

TEST_F(AdminViewTest, ReFreshView)
{
    EXPECT_NO_THROW(view->refreshView());
}

TEST_F(AdminViewTest, ShowCertificationDialog)
{
    Dbo::ptr<User> user;
    Dbo::Transaction t(db->session());
    user = db->session().add(std::make_unique<User>("u4", "Spiderman", "spiderman@gmail.com", Role::Member));
    t.commit();

    EXPECT_EQ(view->certDialog_, nullptr);
    EXPECT_NO_THROW(view->showCertificationDialog(user->getId(), user->getName()));
    EXPECT_NE(view->certDialog_, nullptr);
}

TEST_F(AdminViewTest, PopulateCertificationDialog)
{
    Dbo::Transaction t(db->session());
    user = db->session().add(std::make_unique<User>("u3", "Flash", "Flash@gmail.com", Role::Member));
    t.commit();

    view->showCertificationDialog(user->getId(), user->getName());
    ASSERT_NE(view->certDialog_, nullptr);
    EXPECT_NO_THROW(view->populateCertificationDialog(user->getId()));
}

// The function onCreateCertification was not Implemented to Test

TEST_F(AdminViewTest, OnDeleteCertification)
{
    Dbo::ptr<Certification> cert;
    Dbo::Transaction t(db->session());
    cert = db->session().add(std::make_unique<Certification>("c3", "Scuba Expert", "Tank"));
    t.commit();

    EXPECT_NO_THROW(view->onDeleteCertification(cert->getId()));

    Dbo::Transaction t2(db->session());
    auto deleted = db->session().find<Certification>().where("id = ?")
                                .bind(cert->getId()).resultValue();
    EXPECT_FALSE(deleted);
}

TEST_F(AdminViewTest, OnAddCertToUser)
{
    Dbo::ptr<User> user;
    Dbo::ptr<Certification> cert;
    
    Dbo::Transaction t(db->session());
    user = db->session().add(std::make_unique<User>("u1", "Alice", "alice@example.com", Role::Member));
    cert = db->session().add(std::make_unique<Certification>("c1", "Laser Safety", "Epilog"));
    t.commit();
 

    EXPECT_NO_THROW(view->onAddCertToUser(user->getId(), cert->getId()));

    Dbo::Transaction t2(db->session());
    auto dbUser = db->session().find<User>().where("id = ?").bind(user->getId()).resultValue();
    ASSERT_TRUE(dbUser);
    EXPECT_TRUE(dbUser->hasCertification(cert->getId()));
}

TEST_F(AdminViewTest, OnRemoveCertFromUser)
{
    Dbo::ptr<User> user;
    Dbo::ptr<Certification> cert;

    Dbo::Transaction t(db->session());
    user = db->session().add(std::make_unique<User>("u2", "Bob", "bob@example.com", Role::Member));
    cert = db->session().add(std::make_unique<Certification>("c2", "3D Printer", "Ultimaker"));

    auto dbUser = db->session().find<User>().where("id = ?").bind(user->getId()).resultValue();
    auto dbCert = db->session().find<Certification>().where("id = ?").bind(cert->getId()).resultValue();
    ASSERT_TRUE(dbUser);
    ASSERT_TRUE(dbCert);
    dbUser.modify()->addCertification(dbCert);
    t.commit();
    

    EXPECT_NO_THROW(view->onRemoveCertFromUser(user->getId(), cert->getId()));

    Dbo::Transaction t2(db->session());
    auto dbUser2 = db->session().find<User>().where("id = ?").bind(user->getId()).resultValue();
    ASSERT_TRUE(dbUser2);
    EXPECT_FALSE(dbUser2->hasCertification(cert->getId()));
}
