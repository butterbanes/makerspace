#include "../include/admin.h"

#include "../include/database.h"
#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/Transaction.h>
#include <chrono>

namespace dbo = Wt::Dbo;

Admin::Admin(const std::string& id, const std::string& name, const std::string& email, Role& role, Database& database)
    : User(id, name, email, role)
    , database_(database)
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
}

dbo::collection<dbo::ptr<User>> Admin::listAllUsers() const
{
    return database_.session().find<User>();
}

dbo::collection<dbo::ptr<Certification>> Admin::listAllCertifications() const
{
    return database_.session().find<Certification>();
}

dbo::ptr<User> Admin::findUserById(const std::string& id) const
{
    dbo::Transaction t(database_.session());
    return database_.session().find<User>().where("id = ?").bind(id).resultValue();
}

dbo::ptr<Certification> Admin::findCertificationById(const std::string& certId) const
{
    dbo::Transaction t(database_.session());
    return database_.session().find<Certification>().where("id = ?").bind(certId).resultValue();
}

dbo::collection<dbo::ptr<User>> Admin::searchUsers(const std::string& query) const
{
    std::string searchPattern = "%" + query + "%";
    return database_.session().find<User>().where("name LIKE ? OR email LIKE ?").bind(searchPattern).bind(searchPattern);
}

dbo::ptr<User> Admin::createUser(const std::string& name, const std::string& email, Role role)
{
    dbo::Transaction t(database_.session());

    std::string userId = generateUID();

    while (database_.session().find<User>().where("id = ?").bind(userId).resultValue()) {
        userId = generateUID();
    }

    auto user = database_.session().add(std::make_unique<User>(userId, name, email, role));
    t.commit();

    return user;
}

dbo::ptr<Certification> Admin::createCertification(const std::string& name, const std::string& machineName)
{
    dbo::Transaction t(database_.session());

    std::string certId = generateCID();

    while (database_.session().find<Certification>().where("id = ?").bind(certId).resultValue()) {
        certId = generateCID();
    }

    auto cert = database_.session().add(std::make_unique<Certification>(certId, name, machineName));
    t.commit();

    return cert;
}

std::string Admin::generateUID()
{
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    return "user_" + std::to_string(timestamp);
}

std::string Admin::generateCID()
{
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    return "cert_" + std::to_string(timestamp);
}
