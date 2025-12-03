#include "userDetailsModel.h"
#include "../model/include/authSession.h"
#include "../model/include/enumRole.h"
#include "../model/include/user.h"

#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Auth/User.h>
#include <Wt/Dbo/Transaction.h>
#include <iostream>

namespace dbo = Wt::Dbo;

const Wt::WFormModel::Field UserDetailsModel::NameField = "name";
const Wt::WFormModel::Field UserDetailsModel::EmailField = "email";
const Wt::WFormModel::Field UserDetailsModel::RoleField = "role";

UserDetailsModel::UserDetailsModel(AuthSession& session)
    : Wt::WFormModel()
    , session_(session)
{
    addField(NameField, "Name");
    setValidator(NameField, std::make_shared<Wt::WValidator>(true));

    addField(EmailField, "Email Address");
    setValidator(EmailField, std::make_shared<Wt::WValidator>(true));

    addField(RoleField, "Role");
    setValidator(RoleField, std::make_shared<Wt::WValidator>(true));
}

void UserDetailsModel::save(const Wt::Auth::User& authUser)
{
    std::cerr << "[UserDetailsModel::save] Starting save, user ID: " << authUser.id() << std::endl;

    // Start a transaction for all database operations
    std::cerr << "[UserDetailsModel::save] Creating transaction" << std::endl;
    Wt::Dbo::Transaction t(session_);
    std::cerr << "[UserDetailsModel::save] Transaction created successfully" << std::endl;

    try {
        // Get the AuthInfo for this user
        // doRegister() creates the AuthInfo, and we need to find it in our transaction
        std::string userId = authUser.id();
        std::cerr << "[UserDetailsModel::save] Looking for AuthInfo with ID: " << userId << std::endl;

        // Find AuthInfo by ID directly in the session (within our transaction)
        // The userId is the string representation of the AuthInfo's database ID
        dbo::ptr<AuthInfo> authInfo;
        try {
            // Convert userId string to long for the ID
            std::cerr << "[UserDetailsModel::save] Converting user ID string to long" << std::endl;
            long id = std::stol(userId);
            std::cerr << "[UserDetailsModel::save] Converted ID: " << id << ", querying database" << std::endl;
            authInfo = session_.find<AuthInfo>().where("id = ?").bind(id);
            std::cerr << "[UserDetailsModel::save] Database query completed" << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "[UserDetailsModel::save] Error converting user ID: " << e.what() << std::endl;
            t.commit();
            return;
        }

        if (!authInfo) {
            std::cerr << "[UserDetailsModel::save] Error: AuthInfo not found for user ID " << userId << std::endl;
            t.commit();
            return;
        }

        std::cerr << "[UserDetailsModel::save] Found AuthInfo for user " << userId << std::endl;

        // Get or create the User object
        std::cerr << "[UserDetailsModel::save] Getting user from AuthInfo" << std::endl;
        auto user = authInfo->user();
        std::cerr << "[UserDetailsModel::save] User retrieved, exists: " << (user ? "yes" : "no") << std::endl;

        // Get field values from the model
        std::cerr << "[UserDetailsModel::save] Getting field values from model" << std::endl;
        std::string name = valueText(NameField).toUTF8();
        std::string email = valueText(EmailField).toUTF8();
        std::cerr << "[UserDetailsModel::save] Name: '" << name << "', Email: '" << email << "'" << std::endl;

        // Validate that we have required fields
        if (name.empty() || email.empty()) {
            std::cerr << "[UserDetailsModel::save] Error: Name or email is empty" << std::endl;
            t.commit();
            return;
        }

        // Parse role - default to Member
        Role role = Role::Member;
        std::string roleStr = valueText(RoleField).toUTF8();
        if (roleStr == "Admin" || roleStr == "admin") {
            role = Role::Admin;
        }
        std::cerr << "[UserDetailsModel::save] Role: " << roleStr << std::endl;

        if (!user) {
            // Create a new User object
            std::cerr << "[UserDetailsModel::save] Creating new User with ID: " << userId << ", name: " << name << ", email: " << email << std::endl;

            // Create the user within the transaction
            std::cerr << "[UserDetailsModel::save] Calling session_.add() to create User" << std::endl;
            user = session_.add(std::make_unique<User>(userId, name, email, role));
            std::cerr << "[UserDetailsModel::save] User created, linking to AuthInfo" << std::endl;

            // Link the user to AuthInfo - this must be done within the same transaction
            std::cerr << "[UserDetailsModel::save] Calling authInfo.modify()->setUser()" << std::endl;
            authInfo.modify()->setUser(user);
            std::cerr << "[UserDetailsModel::save] User linked to AuthInfo successfully" << std::endl;
        } else {
            // Update existing user (shouldn't happen during registration, but handle it)
            std::cerr << "[UserDetailsModel::save] Updating existing user" << std::endl;
            user.modify()->setName(name);
            user.modify()->setEmail(email);
        }

        // Commit the transaction - this saves all changes
        std::cerr << "[UserDetailsModel::save] Committing transaction" << std::endl;
        t.commit();
        std::cerr << "[UserDetailsModel::save] Transaction committed successfully" << std::endl;
        std::cerr << "[UserDetailsModel::save] User details saved successfully" << std::endl;
    } catch (const Wt::Dbo::Exception& e) {
        std::cerr << "[UserDetailsModel::save] Database error: " << e.what() << std::endl;
        // Transaction will be rolled back automatically when t goes out of scope
        throw;
    } catch (const std::exception& e) {
        std::cerr << "[UserDetailsModel::save] Standard exception: " << e.what() << std::endl;
        throw;
    }

    std::cerr << "[UserDetailsModel::save] Save method completed" << std::endl;
}
