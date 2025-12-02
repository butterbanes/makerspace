#include "user_unit_tests.h"

TEST_F(UserViewTest, ParameterizedConstructor)
{
    auto user = testApp->root()->addWidget(std::make_unique<UserView>(true));
    ASSERT_NE(user, nullptr);

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(user->widget(0));
    ASSERT_NE(lineBreak, nullptr);

    /* Testing that container was added and checking contents. */
    auto containerAsWWidget = user->findById("containerId");
    ASSERT_NE(containerAsWWidget, nullptr);

    auto container = dynamic_cast<Wt::WContainerWidget*>(containerAsWWidget);
    ASSERT_NE(container, nullptr);

    auto textWidget = dynamic_cast<Wt::WText*>(container->widget(0));
    ASSERT_NE(textWidget, nullptr);

    EXPECT_EQ("Equipment Certified to Operate: \n", textWidget->text());
}
