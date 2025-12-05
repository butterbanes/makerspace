#ifndef UV_H
#define UV_H

#include <Wt/WContainerWidget.h>

// Include user.h BEFORE Wt/Dbo/ptr.h to ensure dbo_traits specialization is seen first
#include "../../model/include/user.h"
#include <Wt/Dbo/ptr.h>

class UserView : public Wt::WContainerWidget {
public:
    UserView() = delete;
    UserView(Wt::Dbo::ptr<User> user);

private:
    Wt::Dbo::ptr<User> user_;
    void displayCertifications();
};

#endif /* UV_H */
