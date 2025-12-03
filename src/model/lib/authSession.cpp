#include "../include/authSession.h"
#include "../include/certification.h"
#include "../include/database.h"
#include "../include/user.h"

#include <Wt/Auth/AuthService.h>
#include <Wt/Auth/AuthThrottle.h>
#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Auth/HashFunction.h>
#include <Wt/Auth/OAuthService.h>
#include <Wt/Auth/PasswordService.h>
#include <Wt/Auth/PasswordStrengthValidator.h>
#include <Wt/Auth/PasswordVerifier.h>
#include <Wt/Dbo/backend/Sqlite3.h>

#include <iostream>
#include <memory>

using namespace Wt;

namespace {
Auth::AuthService myAuthService;
Auth::PasswordService myPasswordService(myAuthService);
std::vector<std::unique_ptr<Auth::OAuthService>> myOAuthServices;
}

void AuthSession::configureAuth()
{
    myAuthService.setAuthTokensEnabled(true, "logincookie");

    myAuthService.setEmailVerificationEnabled(false);
    myAuthService.setEmailVerificationRequired(false);

    auto verifier = std::make_unique<Auth::PasswordVerifier>();
    verifier->addHashFunction(std::make_unique<Auth::BCryptHashFunction>(12));
    myPasswordService.setVerifier(std::move(verifier));

    myPasswordService.setPasswordThrottle(std::make_unique<Auth::AuthThrottle>());

    for (const auto& oAuthService : myOAuthServices) {
        oAuthService->generateRedirectEndpoint();
    }
}

AuthSession::AuthSession(Database& db)
    : database_(db)
{
    auto connection = std::make_unique<Dbo::backend::Sqlite3>(database_.getDatabaseFile());

    connection->setDateTimeStorage(Wt::Dbo::SqlDateTimeType::Date,
        Wt::Dbo::backend::DateTimeStorage::ISO8601AsText);
    connection->setDateTimeStorage(Wt::Dbo::SqlDateTimeType::DateTime,
        Wt::Dbo::backend::DateTimeStorage::ISO8601AsText);

    connection->executeSql("PRAGMA foreign_keys = ON");
    connection->executeSql("PRAGMA journal_mode = WAL");
    connection->executeSql("PRAGMA synchronous = NORMAL");

    setConnection(std::move(connection));

    mapClass<User>("users");
    mapClass<Certification>("certifications");
    mapClass<AuthInfo>("auth_info");
    mapClass<AuthInfo::AuthIdentityType>("auth_identity");
    mapClass<AuthInfo::AuthTokenType>("auth_token");

    users_ = std::make_unique<UserDatabase>(*this);
}

void AuthSession::createTables()
{
    try {
        Dbo::Session::createTables();
        std::cout << "Auth tables created/verified." << std::endl;
    } catch (const Dbo::Exception& e) {
        std::cerr << "Auth tables setup: " << e.what() << std::endl;
    }
}

Auth::AbstractUserDatabase& AuthSession::users()
{
    return *users_;
}

dbo::ptr<AuthInfo> AuthSession::findAuthInfo(const Wt::Auth::User& authUser) const
{
    return users_->find(authUser);
}

dbo::ptr<User> AuthSession::user() const
{
    std::cerr << "[AuthSession::user] Starting, loggedIn: " << (login_.loggedIn() ? "true" : "false") << std::endl;

    if (login_.loggedIn()) {
        const Auth::User& authUser = login_.user();
        Wt::Dbo::Transaction t(const_cast<AuthSession&>(*this));
        std::string userId = authUser.id();
        long id = std::stol(userId);
        AuthSession& session = const_cast<AuthSession&>(*this);
        dbo::ptr<AuthInfo> authInfo = session.find<AuthInfo>().where("id = ?").bind(id);
        std::cerr << "[AuthSession::user] AuthInfo query completed, found: " << (authInfo ? "yes" : "no") << std::endl;

        if (authInfo) {
            std::cerr << "[AuthSession::user] Accessing authInfo->user() relationship" << std::endl;
            dbo::ptr<User> user = authInfo->user();
            std::cerr << "[AuthSession::user] Got user from AuthInfo, valid: " << (user ? "yes" : "no") << std::endl;

            if (user) {
                std::cerr << "[AuthSession::user] Loading User object within transaction" << std::endl;
                std::string userId = user->getId();
                std::cerr << "[AuthSession::user] User object loaded, ID: " << userId << std::endl;
            }

            std::cerr << "[AuthSession::user] Committing transaction" << std::endl;
            t.commit();
            std::cerr << "[AuthSession::user] Transaction committed, returning user" << std::endl;
            return user;
        }

        std::cerr << "[AuthSession::user] AuthInfo not found, committing transaction" << std::endl;
        t.commit();
    } else {
        std::cerr << "[AuthSession::user] User not logged in" << std::endl;
    }

    std::cerr << "[AuthSession::user] Returning null user" << std::endl;
    return dbo::ptr<User>();
}

const Auth::AuthService& AuthSession::auth()
{
    return myAuthService;
}

const Auth::PasswordService& AuthSession::passwordAuth()
{
    return myPasswordService;
}

std::vector<const Auth::OAuthService*> AuthSession::oAuth()
{
    std::vector<const Auth::OAuthService*> result;
    result.reserve(myOAuthServices.size());
    for (const auto& service : myOAuthServices) {
        result.push_back(service.get());
    }
    return result;
}
