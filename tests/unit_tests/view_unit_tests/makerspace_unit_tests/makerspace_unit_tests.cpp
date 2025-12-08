#include "makerspace_unit_tests.h"

TEST_F(MakerspaceTest, ParameterizedConstructor)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    EXPECT_EQ(makerspace->webName, "Makerspace Member Skills Tracker");

    /* initializeDatabase() and initializeAuth() are tested in their own unit tests */

    EXPECT_EQ("MakerSpace", makerspace->title());

    /*
     * No Wt method to get the CSS theme, so just ensured that setting the
     * theme and style sheet does not throw errors.
     */
    EXPECT_NO_THROW(makerspace->setCssTheme("polished"));
    EXPECT_NO_THROW(makerspace->useStyleSheet("makerspace.css"));

    /* headerContainer() tested in its own unit test */

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->root()->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if style class was added to content and root. */
    EXPECT_EQ("content", makerspace->content->styleClass());

    auto contentContainer = dynamic_cast<Wt::WContainerWidget*>(makerspace->root()->widget(2));
    ASSERT_NE(contentContainer, nullptr);

    EXPECT_EQ("content", contentContainer->styleClass());

    EXPECT_NO_THROW({
        makerspace->internalPathChanged().connect([](const std::string& specificPath) { });
    });

    /* handleInternalPath() tested in its own unit test. */

    /* footerContainer() tested in its own unit test. */
}

TEST_F(MakerspaceTest, HeaderContainer)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Creating a fake header container to compare with actual header container. */
    auto header = std::make_unique<Wt::WContainerWidget>();

    header->setId("headerContainerId");
    header->addStyleClass("header");
    header->addWidget(std::make_unique<Wt::WText>("<h1>" + makerspace->webName + "</h1>"));

    /* Getting header container from root. */
    auto foundWidget = makerspace->root()->findById("headerContainerId");
    ASSERT_NE(foundWidget, nullptr);

    /* Casting header container from root to WContainerWidget. */
    auto headerFromRoot = dynamic_cast<Wt::WContainerWidget*>(foundWidget);
    ASSERT_NE(headerFromRoot, nullptr);

    /* Casting both fake text widget and header container text widget to WText. */
    auto textWidget = dynamic_cast<Wt::WText*>(header->widget(0));
    ASSERT_NE(textWidget, nullptr);

    auto textWidgetFromRoot = dynamic_cast<Wt::WText*>(headerFromRoot->widget(0));
    ASSERT_NE(textWidgetFromRoot, nullptr);

    /* Comparing fake header container elements with root header container elements. */
    EXPECT_EQ(header->id(), headerFromRoot->id());
    EXPECT_EQ(header->styleClass(), headerFromRoot->styleClass());
    EXPECT_EQ(textWidget->text(), textWidgetFromRoot->text());
}

TEST_F(MakerspaceTest, FooterContainer)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Creating a fake footer container to compare with actual footer container. */
    auto footer = std::make_unique<Wt::WContainerWidget>();

    footer->setId("footerContainerId");
    footer->addStyleClass("footer");
    footer->addWidget(std::make_unique<Wt::WText>("Developed with C++/Wt"));

    /* Getting footer container from root. */
    auto foundWidget = makerspace->root()->findById("footerContainerId");
    ASSERT_NE(foundWidget, nullptr);

    /* Casting footer contianer from root to WContainerWidget. */
    auto footerFromRoot = dynamic_cast<Wt::WContainerWidget*>(foundWidget);
    ASSERT_NE(footerFromRoot, nullptr);

    /* Casting both fake text widget and footer container text widget to WText. */
    auto textWidget = dynamic_cast<Wt::WText*>(footer->widget(0));
    ASSERT_NE(textWidget, nullptr);

    auto textWidgetFromRoot = dynamic_cast<Wt::WText*>(footerFromRoot->widget(0));
    ASSERT_NE(textWidgetFromRoot, nullptr);

    /* Comparing fake footer container elements with root footer container elements. */
    EXPECT_EQ(footer->id(), footerFromRoot->id());
    EXPECT_EQ(footer->styleClass(), footerFromRoot->styleClass());
    EXPECT_EQ(textWidget->text(), textWidgetFromRoot->text());
}

TEST_F(MakerspaceTest, ShowAuthenticationView)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    makerspace->showAuthenticationView();

    auto textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ(textWidget->text(), "<h2>Welcome to the Makerspace</h2>");

    EXPECT_EQ(makerspace->content->widget(0)->styleClass(), "text-center");

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if authWidget was added. */
    auto authWidget = dynamic_cast<AuthWidget*>(makerspace->content->widget(2));
    ASSERT_NE(authWidget, nullptr);
}

TEST_F(MakerspaceTest, ShowRegistrationView)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    makerspace->showRegistrationView();

    auto textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ(textWidget->text(), "<h2>Registration</h2>");

    EXPECT_EQ(makerspace->content->widget(0)->styleClass(), "text-center");

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if Wt::WAnchor was added. */
    auto anchor = dynamic_cast<Wt::WAnchor*>(makerspace->content->widget(2));
    ASSERT_NE(anchor, nullptr);

    EXPECT_EQ(anchor->link().type(), Wt::LinkType::InternalPath);
    EXPECT_EQ(anchor->link().internalPath(), "/login");
    EXPECT_EQ(anchor->text().toUTF8(), "← Back to Login");

    EXPECT_EQ(makerspace->content->widget(2)->styleClass(), "text-center");
    EXPECT_EQ(makerspace->content->widget(2)->margin(Wt::Side::Bottom).value(), 10);

    /* Testing if registration widget was added. */
    auto regWidget = dynamic_cast<RegistrationWidget*>(makerspace->content->widget(3));
    ASSERT_NE(regWidget, nullptr);
}

TEST_F(MakerspaceTest, ShowAdminView)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Simulating a log in to create current user. */
    Wt::Dbo::Transaction t(*makerspace->authSession_);
    Wt::Auth::User authUser = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    makerspace->authSession_->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "samwise user");
    makerspace->authSession_->users().setEmail(authUser, "samwiseUser@example.com");

    dbo::ptr<AuthInfo> authInfo = makerspace->authSession_->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = makerspace->authSession_->add(std::make_unique<User>(authInfoId, "Samwise User", "samwiseUser@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    makerspace->authSession_->login().login(authUser);

    makerspace->currentUser_ = user;

    makerspace->showAdminView();

    EXPECT_EQ(makerspace->content->widget(0)->styleClass(), "btn btn-secondary float-right");

    auto logoutButton = dynamic_cast<Wt::WPushButton*>(makerspace->content->widget(0));
    ASSERT_NE(logoutButton, nullptr);

    EXPECT_EQ(logoutButton->text(), "Logout");

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if line break was added. */
    lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(2));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing text. */
    auto textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(3));
    ASSERT_NE(textWidget, nullptr);

    std::string userName = makerspace->currentUser_->getName();

    std::stringstream ss;

    ss << "<h3>Admin Panel - Welcome, " << userName << "!</h3>";

    std::string entireString = ss.str();

    EXPECT_EQ(textWidget->text(), entireString);

    /* Testing if line break was added. */
    lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(4));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if adminView was added. */
    auto adminView = dynamic_cast<AdminView*>(makerspace->content->widget(5));
    ASSERT_NE(adminView, nullptr);

    /* Simulate button click. */
    Wt::WMouseEvent event;

    logoutButton->clicked().emit(event);

    /* Making sure logout ran after button click. */
    EXPECT_FALSE(makerspace->currentUser_);
}

TEST_F(MakerspaceTest, ShowUserView)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Simulating a log in to create a current user. */
    Wt::Dbo::Transaction t(*makerspace->authSession_);
    Wt::Auth::User authUser = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    makerspace->authSession_->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "bilbo user");
    makerspace->authSession_->users().setEmail(authUser, "bilboUser@example.com");

    dbo::ptr<AuthInfo> authInfo = makerspace->authSession_->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = makerspace->authSession_->add(std::make_unique<User>(authInfoId, "Bilbo User", "bilboUser@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    makerspace->authSession_->login().login(authUser);

    makerspace->currentUser_ = user;

    makerspace->showUserView();

    EXPECT_EQ(makerspace->content->widget(0)->styleClass(), "btn btn-secondary float-right");

    auto logoutButton = dynamic_cast<Wt::WPushButton*>(makerspace->content->widget(0));
    ASSERT_NE(logoutButton, nullptr);

    EXPECT_EQ(logoutButton->text(), "Logout");

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if line break was added. */
    lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(2));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing text. */
    auto textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(3));
    ASSERT_NE(textWidget, nullptr);

    std::string userName = makerspace->currentUser_->getName();

    std::stringstream ss;

    ss << "<h3>Welcome, " << userName << "!</h3>";

    std::string entireString = ss.str();

    EXPECT_EQ(textWidget->text(), entireString);

    /* Testing if line break was added. */
    lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(4));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if userView was added. */
    auto adminView = dynamic_cast<UserView*>(makerspace->content->widget(5));
    ASSERT_NE(adminView, nullptr);

    /* Simulate button click. */
    Wt::WMouseEvent event;

    logoutButton->clicked().emit(event);

    /* Making sure logout ran after button click. */
    EXPECT_FALSE(makerspace->currentUser_);
}

TEST_F(MakerspaceTest, OnUserLoggedIn)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Simulating logging in as a member. */
    Wt::Dbo::Transaction t(*makerspace->authSession_);
    Wt::Auth::User authUser = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    makerspace->authSession_->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "lydia user");
    makerspace->authSession_->users().setEmail(authUser, "lydiaUser@example.com");

    dbo::ptr<AuthInfo> authInfo = makerspace->authSession_->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = makerspace->authSession_->add(std::make_unique<User>(authInfoId, "Lydia User", "lydiaUser@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    makerspace->authSession_->login().login(authUser);

    EXPECT_NO_THROW(makerspace->onUserLoggedIn(user));

    /* Simulating logging in as admin. */
    Wt::Dbo::Transaction t1(*makerspace->authSession_);
    Wt::Auth::User authUser1 = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser1.isValid());

    makerspace->authSession_->users().addIdentity(authUser1, Wt::Auth::Identity::LoginName, "charlie user");
    makerspace->authSession_->users().setEmail(authUser1, "charlieUser@example.com");

    dbo::ptr<AuthInfo> authInfo1 = makerspace->authSession_->findAuthInfo(authUser1);
    ASSERT_TRUE(authInfo1);
    std::string authInfoId1 = std::to_string(authInfo1.id());

    auto user1 = makerspace->authSession_->add(std::make_unique<User>(authInfoId1, "Charlie User", "charlieUser@example.com", Role::Admin));
    authInfo1.modify()->setUser(user1);

    t1.commit();

    makerspace->authSession_->login().login(authUser1);

    EXPECT_NO_THROW(makerspace->onUserLoggedIn(user1));
}

TEST_F(MakerspaceTest, Logout)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Simulating a log in. */
    Wt::Dbo::Transaction t(*makerspace->authSession_);
    Wt::Auth::User authUser = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    makerspace->authSession_->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "frodo user");
    makerspace->authSession_->users().setEmail(authUser, "frodoUser@example.com");

    dbo::ptr<AuthInfo> authInfo = makerspace->authSession_->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = makerspace->authSession_->add(std::make_unique<User>(authInfoId, "Frodo User", "frodoUser@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    makerspace->authSession_->login().login(authUser);

    makerspace->currentUser_ = user;

    /* Logging out. */
    makerspace->logout();

    /* Making sure currentUser_ got set to null. */
    EXPECT_FALSE(makerspace->currentUser_);

    /* Making sure showAuthenticationView() ran */
    auto textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ(textWidget->text(), "<h2>Welcome to the Makerspace</h2>");
}

TEST_F(MakerspaceTest, HandleInternalPath)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Checking default */
    EXPECT_EQ(makerspace->internalPath(), "/");

    /* Registration View path */
    makerspace->setInternalPath("/register");
    makerspace->handleInternalPath(makerspace->internalPath());
    EXPECT_EQ(makerspace->internalPath(), "/register");

    auto textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ(textWidget->text(), "<h2>Registration</h2>");

    /* Authentication View paths */
    makerspace->setInternalPath("/login");
    makerspace->handleInternalPath(makerspace->internalPath());
    EXPECT_EQ(makerspace->internalPath(), "/login");

    textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ(textWidget->text(), "<h2>Welcome to the Makerspace</h2>");

    makerspace->setInternalPath("/");
    makerspace->handleInternalPath(makerspace->internalPath());
    EXPECT_EQ(makerspace->internalPath(), "/");

    textWidget = dynamic_cast<Wt::WText*>(makerspace->content->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ(textWidget->text(), "<h2>Welcome to the Makerspace</h2>");

    /* Making sure other paths cannot be used. */
    makerspace->setInternalPath("/fakePath");
    makerspace->handleInternalPath(makerspace->internalPath());
    EXPECT_EQ(makerspace->internalPath(), "/login");

    /* Simulating a login as a member. */
    Wt::Dbo::Transaction t(*makerspace->authSession_);
    Wt::Auth::User authUser = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser.isValid());

    makerspace->authSession_->users().addIdentity(authUser, Wt::Auth::Identity::LoginName, "new user");
    makerspace->authSession_->users().setEmail(authUser, "newUser@example.com");

    dbo::ptr<AuthInfo> authInfo = makerspace->authSession_->findAuthInfo(authUser);
    ASSERT_TRUE(authInfo);
    std::string authInfoId = std::to_string(authInfo.id());

    auto user = makerspace->authSession_->add(std::make_unique<User>(authInfoId, "New User", "newUser@example.com", Role::Member));

    authInfo.modify()->setUser(user);

    t.commit();

    makerspace->authSession_->login().login(authUser);

    makerspace->currentUser_ = user;

    EXPECT_NO_THROW(
        if (makerspace->currentUser_ && makerspace->currentUser_->isAdmin()) {
            makerspace->showAdminView();
        } else {
            makerspace->showUserView();
        });

    EXPECT_NE(makerspace->currentUser_->isAdmin(), true);

    /* Simulating a login as admin. */
    Wt::Dbo::Transaction t1(*makerspace->authSession_);
    Wt::Auth::User authUser1 = makerspace->authSession_->users().registerNew();
    EXPECT_TRUE(authUser1.isValid());

    makerspace->authSession_->users().addIdentity(authUser1, Wt::Auth::Identity::LoginName, "new1 user");
    makerspace->authSession_->users().setEmail(authUser1, "new1User@example.com");

    dbo::ptr<AuthInfo> authInfo1 = makerspace->authSession_->findAuthInfo(authUser1);
    ASSERT_TRUE(authInfo1);
    std::string authInfoId1 = std::to_string(authInfo1.id());

    auto user1 = makerspace->authSession_->add(std::make_unique<User>(authInfoId1, "New1 User", "new1User@example.com", Role::Admin));
    authInfo1.modify()->setUser(user1);

    t1.commit();

    makerspace->authSession_->login().login(authUser1);

    makerspace->currentUser_ = user1;

    EXPECT_NO_THROW(
        if (makerspace->currentUser_ && makerspace->currentUser_->isAdmin()) {
            makerspace->showAdminView();
        } else {
            makerspace->showUserView();
        });

    EXPECT_EQ(makerspace->currentUser_->isAdmin(), true);
}

TEST_F(MakerspaceTest, InitializeDatabase)
{
    /* already called in constructor */
    makerspace = std::make_unique<MakerSpace>(*env);

    EXPECT_NE(makerspace->db, nullptr);

    /* createTables() was unit tested in other test suite */
}

TEST_F(MakerspaceTest, InitializeAuth)
{
    /* already called in constructor */
    makerspace = std::make_unique<MakerSpace>(*env);

    /* configureAuth() was unit tested in other test suite */

    EXPECT_NE(makerspace->authSession_, nullptr);

    /* createTables() was unit tested in other test suite */
}
