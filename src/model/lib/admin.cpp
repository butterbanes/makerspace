#include "../include/admin.h"

#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/Transaction.h>
#include <chrono>

namespace dbo = Wt::Dbo;

Admin::Admin(const std::string& id, const std::string& name, const std::string& email, Role& role, dbo::Session& session)
    : User(id, name, email, role)
    , dboSession(session)
{
	role = Role::Admin;
	this->role = role;
}

void Admin::assignCertification(User& user, std::shared_ptr<Certification> cert)
{
    user.addCertification(cert);
    // TODO: persist certification relationship once mapping layer exists.
}

void Admin::removeCertification(User& user, const std::string& certId)
{
    user.removeCertification(certId);
    // TODO: persist certification relationship once mapping layer exists.
}

dbo::collection<dbo::ptr<User>> Admin::listAllUsers() const
{
    // Note: Caller must wrap iteration in a transaction
    return const_cast<dbo::Session&>(dboSession).find<User>();
}

dbo::collection<dbo::ptr<Certification>> Admin::listAllCertifications() const
{
    // Note: Caller must wrap iteration in a transaction
    return const_cast<dbo::Session&>(dboSession).find<Certification>();
}

dbo::ptr<User> Admin::findUserById(const std::string& id) const
{
    dbo::Transaction transaction(const_cast<dbo::Session&>(dboSession));
    return const_cast<dbo::Session&>(dboSession).find<User>().where("id = ?").bind(id).resultValue();
}

dbo::ptr<Certification> Admin::findCertificationById(const std::string& certId) const
{
    dbo::Transaction transaction(const_cast<dbo::Session&>(dboSession));
    return const_cast<dbo::Session&>(dboSession).find<Certification>().where("id = ?").bind(certId).resultValue();
}

dbo::collection<dbo::ptr<User>> Admin::searchUsers(const std::string& query) const
{
    if (query.empty())
    {
        return const_cast<dbo::Session&>(dboSession).find<User>();
    }

    std::string pattern = "%" + query + "%";
    return const_cast<dbo::Session&>(dboSession).find<User>()
        .where("name LIKE ? OR email LIKE ?")
        .bind(pattern)
        .bind(pattern);
}

dbo::ptr<User> Admin::createUser(const std::string& name, const std::string& email, Role role)
{
    dbo::Transaction transaction(const_cast<dbo::Session&>(dboSession));
    std::string newUserId = generateUID();
    dbo::ptr<User> newUser = const_cast<dbo::Session&>(dboSession).add(std::make_unique<User>(newUserId, name, email, role));
    transaction.commit();
    return newUser;
}

dbo::ptr<Certification> Admin::createCertification(const std::string& name, const std::string& machineName)
{
    dbo::Transaction transaction(const_cast<dbo::Session&>(dboSession));
    std::string newCertId = generateCID();
    dbo::ptr<Certification> newCert =
        const_cast<dbo::Session&>(dboSession).add(std::make_unique<Certification>(newCertId, name, machineName));
    transaction.commit();
    return newCert;
}

std::string Admin::generateUID()
{
    // Simple timestamp-based ID
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    return "user_" + std::to_string(timestamp);
}

std::string Admin::generateCID()
{
    // Simple timestamp-based ID
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    return "cert_" + std::to_string(timestamp);
}
