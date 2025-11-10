#ifndef ADMIN_H
#define ADMIN_H

#include "certification.h"
#include "enumRole.h"
#include "user.h"

class Admin : User 
{
    public:
        Admin() = delete;
        Admin(const std::string&, const std::string&, const std::string&);
        
        void assignCertification(User&, std::shared_ptr<Certification>);
        void removeCertification(User&, const std::string&);

        std::vector<std::shared_ptr<User>> listAllUsers() const;
        std::vector<std::shared_ptr<Certification>> listAllCertifications() const;
        
        std::shared_ptr<User> findUserById(const std::string&) const;
        std::shared_ptr<Certification> findCertificationById(const std::string&) const;
        
        std::vector<std::shared_ptr<User>> searchUsers(const std::string&) const;

        std::shared_ptr<User> createUser(
                const std::string&,
                const std::string&,
                Role
                );
        std::shared_ptr<Certification> createCertification(
                const std::string&,
                const std::string&
                );

    private:
        std::vector<std::shared_ptr<User>>          users;
        std::vector<std::shared_ptr<Certification>> certifications;
        std::string                                 generateUID();
        std::string                                 generateCID();
};

#endif /*ADMIN_H*/
