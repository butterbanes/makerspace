#include <Wt/WApplication.h>
#include <Wt/WText.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WBreak.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WComboBox.h>
#include <Wt/WString.h>
#include <string>

#ifndef MS_H
#define MS_H

class MakerSpace : public Wt::WApplication
{
    public:
        MakerSpace() = delete;
        MakerSpace(const Wt::WEnvironment& env);
    private:
	//void navigationContainer();
	void headerContainer();
	void footerContainer();
        //void onInternalPathChange();

        void showAdminView();
        void showUserView();
        
        Wt::WLineEdit*          name;
        Wt::WLineEdit*          password;
	Wt::WContainerWidget*   content;
	std::string             webName;

};

#endif
