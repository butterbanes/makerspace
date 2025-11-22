#include <Wt/WApplication.h>
#include <Wt/WBreak.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include <format>


#ifndef UV_H
#define UV_H

class UserView : public Wt::WContainerWidget//Application
{
    public:
        UserView() = delete;
        UserView(bool status);
//        UserView(const Wt::WEnvironment& env);

    private:
        //User                currUser_;
        //std::vector<std::shared_ptr<Certification>> userCert_;

};

#endif /* UV_H */
