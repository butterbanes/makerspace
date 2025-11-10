#ifndef USER_H
#define USER_H
#include <algorithm>
#include <cstdint>
#include <string>
#include <memory>
#include <vector>

#include "certification.h"
#include "enumRole.h"

class User
{
    public:
        User() = delete;

        User(const std::string&, const std::string&, const std::string&, Role);
        
        const std::string& getId() const;
        const std::string& getName() const;
        const std::string& getEmail() const;
        const std::vector<std::shared_ptr<Certification>>& getCertifications() const;
        
        void  setName(const std::string&);
        void  setEmail(const std::string&);
        void  setPassword(const std::string&);
        
        void  addCertification(std::shared_ptr<Certification>);
        void  removeCertification(const std::string&);
        bool  hasCertification(const std::string&) const;
        
        bool  verifyPassword(const std::string&) const;

    private:
        std::string id;
        std::string name;
        std::string email;
        std::string passwordHash;
        std::vector<std::shared_ptr<Certification>> certifications;
        Role role;
        
};

#endif /*USER_H*/
