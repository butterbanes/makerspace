#include "../include/admin.h"

#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/Transaction.h>
#include <chrono>

namespace dbo = Wt::Dbo;

Admin::Admin(const std::string& id, const std::string& name, const std::string& email, Role& role)
    : User(id, name, email, role)
{
    role = Role::Admin;
    this->role = role;
}

void Admin::assignCertification(User& user, dbo::ptr<Certification> cert)
{
    user.addCertification(cert);
}

void Admin::removeCertification(User& user, const std::string& certId)
{
    user.removeCertification(certId);
    // TODO: persist certification relationship once mapping layer exists.
}

dbo::collection<dbo::ptr<User>> Admin::listAllUsers() const
{
    // Stub implementation - return empty collection
    return dbo::collection<dbo::ptr<User>>();
}

dbo::collection<dbo::ptr<Certification>> Admin::listAllCertifications() const
{
    // Stub implementation - return empty collection
    return dbo::collection<dbo::ptr<Certification>>();
}

dbo::ptr<User> Admin::findUserById(const std::string& id) const
{
    // Stub implementation - return null pointer
    (void)id; // suppress unused parameter warning
    return dbo::ptr<User>();
}

dbo::ptr<Certification> Admin::findCertificationById(const std::string& certId) const
{
    // Stub implementation - return null pointer
    (void)certId; // suppress unused parameter warning
    return dbo::ptr<Certification>();
}

dbo::collection<dbo::ptr<User>> Admin::searchUsers(const std::string& query) const
{
    // Stub implementation - return empty collection
    (void)query; // suppress unused parameter warning
    return dbo::collection<dbo::ptr<User>>();
}

dbo::ptr<User> Admin::createUser(const std::string& name, const std::string& email, Role role)
{
    // Stub implementation - return null pointer
    (void)name;
    (void)email;
    (void)role; // suppress unused parameter warnings
    return dbo::ptr<User>();
}

dbo::ptr<Certification> Admin::createCertification(const std::string& name, const std::string& machineName)
{
    // Stub implementation - return null pointer
    (void)name;
    (void)machineName; // suppress unused parameter warnings
    return dbo::ptr<Certification>();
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
