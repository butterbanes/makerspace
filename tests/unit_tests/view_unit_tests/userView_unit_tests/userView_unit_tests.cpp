#include "userView_unit_tests.h"

TEST_F(UserViewTest, ParameterizedConstructor)
{
    ASSERT_NE(view, nullptr);

    /* Testing if line break was added. */
    auto lineBreak = dynamic_cast<Wt::WBreak*>(view->widget(0));
    ASSERT_NE(lineBreak, nullptr);
}

TEST_F(UserViewTest, DisplayCertifications)
{
    /*
     * Cannot test section container directly since created locally and never
     * added to the root container. This will need to be directly tested in
     * integration tests.
     */
    view->clear();
    EXPECT_NO_THROW(view->displayCertifications());
}
