#include "userView.h"

UserView::UserView(bool status)/*const Wt::WEnvironment& env)
    : WApplication(env)*/
{
//    setTitle("MMST - User");

//    fetch user name from class;
//        std::string UserName = currUser_->getName();
//    addWidget(std::make_unique<Wt::WText>(UserName)); //OR
//    addWidget(std::make_unique<Wt::WText>(currUser_->getName()));


    addWidget(std::make_unique<Wt::WBreak>());

	// Added container as a widget for testing; please remove if not intended.
    auto container = addWidget(std::make_unique<Wt::WContainerWidget>());
//    container->addWidget(std::make_unique<Wt::WText>("Equiptment Certified to Operate"));

	container->setId("containerId");
    container->addNew<Wt::WText>("Equipment Certified to Operate: \n");
    
        //userCert_ = currUser_->getCertifications();//are they -> or .
/*    for (size_t i = 0; i < userCert_.size(); i++)
    {
        std::string certMachine_;
        std::string machineName_;
        certMachine_ = userCert_[i]->getName();
        machineName_ = userCert_[i]->getMachineName();

        std::string formatStr_ = std::format(
        "{0:.20s} ----------- Certification to Operate: {1:.20s}", machineName_, certMachine_);

        container->addWidget<Wt::WText>(formatStr_);
    }
*/

}

