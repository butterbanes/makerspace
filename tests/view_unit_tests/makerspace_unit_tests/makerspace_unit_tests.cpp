#include "makerspace_unit_tests.h"

/*
TEST_F(MakerspaceTest, ParameterizedConstructor)
{
		
}
*/

TEST_F(MakerspaceTest, HeaderContainer)
{
	makerspace = std::make_unique<MakerSpace>(*env);

	auto header = std::make_unique<Wt::WContainerWidget>();

	header->setId("headerContainerId");
	header->addStyleClass("header");
	header->addWidget(std::make_unique<Wt::WText>("<h1>" + makerspace->webName + "</h1>"));

	auto foundWidget = makerspace->root()->findById("headerContainerId");
	ASSERT_NE(foundWidget, nullptr);
	
	auto headerFromRoot = 
		dynamic_cast<Wt::WContainerWidget*>(foundWidget);
	ASSERT_NE(headerFromRoot, nullptr);

	auto textWidget =
		dynamic_cast<Wt::WText*>(header->widget(0));
	ASSERT_NE(textWidget, nullptr);

	auto textWidgetFromRoot =
		dynamic_cast<Wt::WText*>(headerFromRoot->widget(0));
	ASSERT_NE(textWidgetFromRoot, nullptr);
		
	EXPECT_EQ(header->id(), headerFromRoot->id());
	EXPECT_EQ(header->styleClass(), headerFromRoot->styleClass());
	EXPECT_EQ(textWidget->text(), textWidgetFromRoot->text());
}

/*
TEST_F(MakerspaceTest, FooterContainer)
{

}

TEST_F(MakerspaceTest, ShowAdminView)
{

}

TEST_F(MakerspaceTest, ShowUserView)
{

}
*/
