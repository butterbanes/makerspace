#ifndef AUTH_SESSION_H
#define AUTH_SESSION_H

#include <Wt/Auth/Dbo/UserDatabase.h>
#include <Wt/Auth/Login.h>
#include <Wt/Dbo/Session.h>
#include <Wt/Dbo/ptr.h>
#include <memory>
#include <vector>

#include "database.h"
#include "user.h"

namespace dbo = Wt::Dbo;
using UserDatabase = Wt::Auth::Dbo::UserDatabase<AuthInfo>;

class AuthSession : public dbo::Session {
public:
    static void configureAuth();
    explicit AuthSession(Database& db);
    dbo::ptr<User> user() const;
    Wt::Auth::AbstractUserDatabase& users();
    // Helper method to get AuthInfo from AuthUser
    dbo::ptr<AuthInfo> findAuthInfo(const Wt::Auth::User& authUser) const;
    Wt::Auth::Login& login() { return login_; }
    static const Wt::Auth::AuthService& auth();
    static const Wt::Auth::PasswordService& passwordAuth();
    static std::vector<const Wt::Auth::OAuthService*> oAuth();
    void createTables();

private:
    std::unique_ptr<UserDatabase> users_;
    Wt::Auth::Login login_;
    Database& database_;
};

#endif // AUTH_SESSION_H
