#ifndef USER_DETAILS_MODEL_H
#define USER_DETAILS_MODEL_H

#include <Wt/WFormModel.h>

class AuthSession;

class UserDetailsModel : public Wt::WFormModel {
public:
    static const Wt::WFormModel::Field NameField;
    static const Wt::WFormModel::Field EmailField;
    static const Wt::WFormModel::Field RoleField;

    UserDetailsModel(AuthSession& session);

    void save(const Wt::Auth::User& authUser);

private:
    AuthSession& session_;
};

#endif // USER_DETAILS_MODEL_H
