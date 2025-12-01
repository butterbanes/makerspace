#include "makerspace_unit_tests.h"

TEST_F(MakerspaceTest, ParameterizedConstructor)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    EXPECT_EQ("Makerspace Member Skills Tracker", makerspace->webName);
    EXPECT_EQ("MakerSpace", makerspace->title());

    /*
     * No Wt method to get the CSS theme, so just ensured that setting the
     * theme does not throw errors.
     */
    EXPECT_NO_THROW(makerspace->setCssTheme("polished"));

    /* headerContainer() tested in HeaderContainer unit test. */

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->root()->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing if style class was added to content and root. */
    EXPECT_EQ("content", makerspace->content->styleClass());

    auto contentContainer = dynamic_cast<Wt::WContainerWidget*>(makerspace->root()->widget(2));
    ASSERT_NE(contentContainer, nullptr);

    EXPECT_EQ("content", contentContainer->styleClass());

    /* Ensuring WLineEdit added to content and name is set. */
    auto lineEdit = dynamic_cast<Wt::WLineEdit*>(makerspace->content->widget(0));
    ASSERT_NE(lineEdit, nullptr);

    ASSERT_NE(makerspace->name, nullptr);

    /* Testing if line break was added. */
    lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(1));
    ASSERT_NE(lineBreak, nullptr);

    /* Ensuring WLineEdit added to content and password is set. */
    lineEdit = dynamic_cast<Wt::WLineEdit*>(makerspace->content->widget(2));
    ASSERT_NE(lineEdit, nullptr);

    ASSERT_NE(makerspace->password, nullptr);

    /* Testing if line break was added. */
    lineBreak = dynamic_cast<Wt::WBreak*>(makerspace->content->widget(3));
    ASSERT_NE(lineBreak, nullptr);

    /* Login button tested in ShowAdminView and ShowUserView unit tests. */
    /* footerContainer() tested in FooterContainer unit test. */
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

// This test is intended to fail since admin is not chosen (and also not integrated yet).
// Will uncomment once admin is integrated.
/*
TEST_F(MakerspaceTest, ShowAdminView)
{
        makerspace = std::make_unique<MakerSpace>(*env);

        // Simulate button click.
        auto loginButton =
                dynamic_cast<Wt::WPushButton*>(makerspace->content->widget(4));
        ASSERT_NE(loginButton, nullptr);

        Wt::WMouseEvent event;

        loginButton->clicked().emit(event);

        EXPECT_EQ(makerspace->content->count(), 1);

        // Checking that AdminManager widget was added to content.
        auto testUser =
                dynamic_cast<AdminManager*>(makerspace->content->widget(0));
        ASSERT_NE(testUser, nullptr);
}
*/

TEST_F(MakerspaceTest, ShowUserView)
{
    makerspace = std::make_unique<MakerSpace>(*env);

    /* Simulate button click. */
    auto loginButton = dynamic_cast<Wt::WPushButton*>(makerspace->content->widget(4));
    ASSERT_NE(loginButton, nullptr);

    Wt::WMouseEvent event;

    loginButton->clicked().emit(event);

    EXPECT_EQ(makerspace->content->count(), 1);

    /* Checking that UserView widget was added to content. */
    auto testUser = dynamic_cast<UserView*>(makerspace->content->widget(0));
    ASSERT_NE(testUser, nullptr);
}
