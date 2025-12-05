#ifndef ADMIN_H
#define ADMIN_H

#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/Session.h>

#include "certification.h"
#include "enumRole.h"
#include "user.h"

// Forward declaration
class Database;

class Admin : public User {
public:
    Admin() = delete;

    Admin(const std::string&, const std::string&, const std::string&, Role&, Database&);

    void assignCertification(User&, Wt::Dbo::ptr<Certification>);
    void removeCertification(User&, const std::string&);

    Wt::Dbo::collection<Wt::Dbo::ptr<User>> listAllUsers() const;
    Wt::Dbo::collection<Wt::Dbo::ptr<Certification>> listAllCertifications() const;

    Wt::Dbo::ptr<User> findUserById(const std::string&) const;
    Wt::Dbo::ptr<Certification> findCertificationById(const std::string&) const;

    Wt::Dbo::collection<Wt::Dbo::ptr<User>> searchUsers(const std::string&) const;

    Wt::Dbo::ptr<User> createUser(
        const std::string&,
        const std::string&,
        Role);
    Wt::Dbo::ptr<Certification> createCertification(
        const std::string&,
        const std::string&);

private:
    Database& database_;
    std::string generateUID();
    std::string generateCID();
};

#endif /*ADMIN_H*/
