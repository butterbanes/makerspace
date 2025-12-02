#include <memory>//may not need, added from PetShop
#include <utility>//from Pet Shop, may not need

#include <Wt/WAnchor.h>
#include <Wt/WBootstrap5Theme.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WText.h>

#include "Makerspace.h"
//#include "signInView.h"
//I refurbished the whole thing

using namespace Wt;
//using namespace makerSpace;

MakerSpace::MakerSpace(const Wt::WEnvironment& env)
	: WApplication{env}, webName{"Makerspace Member Skills Tracker"}
{
	setTitle("MakerSpace");
        //We could copy his .css for reference
        //useStyleSheet(N/A);

        setCssTheme("polished");

	// Initial title of webpage
	headerContainer();

	root()->addWidget(std::make_unique<Wt::WBreak>());

        auto contentContainer = std::make_unique<WContainerWidget>();
        contentContainer->addStyleClass("content");
        content = contentContainer.get();
        root()->addWidget(std::move(contentContainer));


	// Widget to get the username
	name = content->addWidget(std::make_unique<Wt::WLineEdit>());

	content->addWidget(std::make_unique<Wt::WBreak>());

	// Widget to get the password
	password = content->addWidget(std::make_unique<Wt::WLineEdit>());

	content->addWidget(std::make_unique<Wt::WBreak>());

	// Login button
	auto loginButton = content->addWidget(std::make_unique<Wt::WPushButton>("Login"));
        loginButton->clicked().connect([=]
        {
                content->clear();
                //if (authorized)
                //{
                //      if (admin) showAdminView();
                //      else showUserView();
                //}
                showUserView();
        });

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
//Kara's Page        content->addWidget(std::make_unique<adminView>());
}

void MakerSpace::showUserView()
{
        assert(content != nullptr);
        content->addWidget(std::make_unique<UserView>(true));
}

/*void MakerSpace:: navigationCenter()
{
        auto nav = std::make_unique<WContainerWidget>();
        nav->
}*/
