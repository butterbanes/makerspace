#ifndef USER_H
#define USER_H
#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include <Wt/Dbo/Dbo.h>

#include "certification.h"
#include "enumRole.h"

class User {
public:
    // Default constructor for Wt::Dbo's which run "SELECT * FROM users"
    User() = default;

    User(const std::string&, const std::string&, const std::string&, Role);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    const std::string& getPassword() const;
    const bool         isAdmin() const;
    const std::vector<std::shared_ptr<Certification>>& getCertifications() const;

    void setName(const std::string&);
    void setEmail(const std::string&);
    void setPassword(const std::string&);

    void addCertification(std::shared_ptr<Certification>);
    void removeCertification(const std::string&);
    bool hasCertification(const std::string&) const;

    bool verifyPassword(const std::string&) const;

    template<class Action>
    void persist(Action& a);

private:
    friend struct Wt::Dbo::dbo_traits<User>;

    std::string id;
    std::string name;
    std::string email;
    std::string passwordHash;
    std::vector<std::shared_ptr<Certification>> certifications;

protected:
	Role role;
};

namespace Wt {
namespace Dbo {

// Traits tell Wt::Dbo how the C++ type maps onto the database (ID type, table name).
template<>
struct dbo_traits<User> : public dbo_default_traits {
    typedef std::string IdType;

    // We provide IDs manually (not auto-generated)
    static IdType invalidId() { return {}; }
    
    // Specify that we're using a natural key (the 'id' field in the class)
    static const char *surrogateIdField() { return nullptr; }
    
    // Physical table backing this entity.
    static const char* tableName() { return "users"; }
};

} // namespace Dbo
} // namespace Wt

template<class Action>
void User::persist(Action& a)
{
    Wt::Dbo::id(a, id, "id");
    Wt::Dbo::field(a, name, "name");
    Wt::Dbo::field(a, email, "email");
    Wt::Dbo::field(a, passwordHash, "password_hash");
    Wt::Dbo::field(a, role, "role");
}

#endif /*USER_H*/
