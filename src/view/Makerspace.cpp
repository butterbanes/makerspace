#include <Wt/WAnchor.h>
#include <Wt/WBootstrap5Theme.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WText.h>
#include <iostream>

#include "../model/include/authSession.h"
#include "Makerspace.h"
#include "authWidget.h"
#include "registrationWidget.h"
#include <Wt/Auth/PasswordService.h>
#include <Wt/Auth/RegistrationModel.h>

// I refurbished the whole thing

using namespace Wt;

MakerSpace::MakerSpace(const Wt::WEnvironment& env)
    : Wt::WApplication(env)
    , content(nullptr)
    , webName("Makerspace Member Skills Tracker")
    , db(nullptr)
    , authSession_(nullptr)
    , currentUser_(nullptr)
{
    initializeDatabase();
    initializeAuth();

    setTitle("MakerSpace");
    setCssTheme("polished");
    useStyleSheet("makerspace.css");

    headerContainer();

    root()->addWidget(std::make_unique<Wt::WBreak>());

    auto contentContainer = std::make_unique<WContainerWidget>();
    contentContainer->addStyleClass("content");
    content = contentContainer.get();
    root()->addWidget(std::move(contentContainer));

    internalPathChanged().connect(this, &MakerSpace::handleInternalPath);

    handleInternalPath(internalPath());

    footerContainer();
};

void MakerSpace::headerContainer()
{
    auto header = std::make_unique<Wt::WContainerWidget>();
    header->setId("headerContainerId");
    header->addStyleClass("header");
    header->addWidget(std::make_unique<Wt::WText>("<h1>" + webName + "</h1>"));
    root()->addWidget(std::move(header));
}

void MakerSpace::footerContainer()
{
    auto footer = std::make_unique<Wt::WContainerWidget>();
    footer->setId("footerContainerId");
    footer->addStyleClass("footer");
    footer->addWidget(std::make_unique<Wt::WText>("Developed with C++/Wt"));
    root()->addWidget(std::move(footer));
}

/*void MakerSpace::onInternalPathChange()
{
        assert(content != nullptr);

        content->clear();
        if (internalPath() == "/home")
        {
                //if User is Admin
                        //showAdminPage();
                //else
                        //showUserPage();
        }
        else
                setInternalPath("/home", true);
}*/

void MakerSpace::showAdminView()
{
    assert(content != nullptr);
    content->clear();

    auto logoutButton = content->addWidget(std::make_unique<Wt::WPushButton>("Logout"));
    logoutButton->clicked().connect(this, &MakerSpace::logout);
    logoutButton->setStyleClass("btn btn-secondary float-right");

    content->addWidget(std::make_unique<Wt::WBreak>());
    content->addWidget(std::make_unique<Wt::WBreak>());

    if (currentUser_) {	
		std::string user = currentUser_->getName();

		std::string text = std::string("<h3>Admin Panel - Welcome, ") + user + std::string("!</h3>");
        content->addWidget(std::make_unique<Wt::WText>(text));
        content->addWidget(std::make_unique<Wt::WBreak>());
    }

    content->addWidget(std::make_unique<AdminView>(db, currentUser_));
}

void MakerSpace::showUserView()
{
    assert(content != nullptr);
    content->clear();

    auto logoutButton = content->addWidget(std::make_unique<Wt::WPushButton>("Logout"));
    logoutButton->clicked().connect(this, &MakerSpace::logout);
    logoutButton->setStyleClass("btn btn-secondary float-right");

    content->addWidget(std::make_unique<Wt::WBreak>());
    content->addWidget(std::make_unique<Wt::WBreak>());
	
    if (currentUser_) {
		std::string user = currentUser_->getName();

		std::string text = std::string("<h3>Welcome, ") + user + std::string("!</h3>");
        content->addWidget(std::make_unique<Wt::WText>(text));
        content->addWidget(std::make_unique<Wt::WBreak>());

        content->addWidget(std::make_unique<UserView>(currentUser_));
    }
}

void MakerSpace::initializeDatabase()
{
    this->db = new Database("makerspace.db");

    try {
        db->createTables();
    } catch (const std::exception& e) {
        std::cerr << "Database setup: " << e.what() << std::endl;
    }
}

void MakerSpace::initializeAuth()
{
    AuthSession::configureAuth();

    authSession_ = new AuthSession(*db);

    try {
        authSession_->createTables();
    } catch (const std::exception& e) {
        std::cerr << "Auth tables setup: " << e.what() << std::endl;
    }
}
void MakerSpace::handleInternalPath(const std::string& path)
{
    if (path == "/register") {
        showRegistrationView();
    } else if (path == "/login" || path == "/") {
        showAuthenticationView();
    } else {
        if (authSession_ && authSession_->login().loggedIn()) {
            if (currentUser_ && currentUser_->isAdmin()) {
                showAdminView();
            } else {
                showUserView();
            }
        } else {
            setInternalPath("/login", true);
        }
    }
}

void MakerSpace::showAuthenticationView()
{
    content->clear();

    auto welcomeText = content->addWidget(std::make_unique<Wt::WText>("<h2>Welcome to the Makerspace</h2>"));
    welcomeText->setStyleClass("text-center");

    content->addWidget(std::make_unique<Wt::WBreak>());

    if (authSession_) {
        content->addWidget(std::make_unique<AuthWidget>(*authSession_, this));
    }
}

void MakerSpace::showRegistrationView()
{
    content->clear();

    auto welcomeText = content->addWidget(std::make_unique<Wt::WText>("<h2>Registration</h2>"));
    welcomeText->setStyleClass("text-center");

    content->addWidget(std::make_unique<Wt::WBreak>());

    auto backLink = content->addWidget(std::make_unique<Wt::WAnchor>(Wt::WLink(Wt::LinkType::InternalPath, "/login"), "← Back to Login"));
    backLink->setStyleClass("text-center");
    backLink->setMargin(10, Wt::Side::Bottom);

    if (authSession_) {
        auto registrationWidget = std::make_unique<RegistrationWidget>(*authSession_, nullptr);
        std::unique_ptr<Wt::Auth::RegistrationModel> model = std::make_unique<Wt::Auth::RegistrationModel>(
            AuthSession::auth(), authSession_->users(), authSession_->login());
        model->addPasswordAuth(&AuthSession::passwordAuth());
        registrationWidget->setModel(std::move(model));

        content->addWidget(std::move(registrationWidget));
    }
}
void MakerSpace::onUserLoggedIn(Wt::Dbo::ptr<User> user)
{
    currentUser_ = user;

    if (user && user->isAdmin()) {
        showAdminView();
    } else {
        showUserView();
    }
}

void MakerSpace::logout()
{
    if (authSession_) {
        authSession_->login().logout();
    }
    currentUser_ = nullptr;
    showAuthenticationView();
}
