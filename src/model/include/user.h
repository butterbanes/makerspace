#ifndef USER_H
#define USER_H
#include <string>

#include <Wt/Auth/Dbo/AuthInfo.h>
#include <Wt/Dbo/Dbo.h>

#include "certification.h"
#include "enumRole.h"

// Forward declaration
class User;
// Define AuthInfo type for Wt authentication
using AuthInfo = Wt::Auth::Dbo::AuthInfo<User>;

class User {
public:
    // Default constructor for Wt::Dbo's which run "SELECT * FROM users"
    User() = default;

    User(const std::string&, const std::string&, const std::string&, Role);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    const std::string& getPassword() const;
    const bool isAdmin() const;
    const Wt::Dbo::collection<Wt::Dbo::ptr<Certification>>& getCertifications() const;

    void setName(const std::string&);
    void setEmail(const std::string&);
    void setPassword(const std::string&);

    void addCertification(Wt::Dbo::ptr<Certification>);
    void removeCertification(const std::string&);
    bool hasCertification(const std::string&) const;

    bool verifyPassword(const std::string&) const;

    template <class Action>
    void persist(Action& a);

private:
    friend struct Wt::Dbo::dbo_traits<User>;

    std::string id;
    std::string name;
    std::string email;
    std::string passwordHash; // Keep for backward compatibility during migration
    Wt::Dbo::collection<Wt::Dbo::ptr<Certification>> certifications;
    Wt::Dbo::weak_ptr<AuthInfo> authInfo; // Link to Wt AuthInfo

protected:
    Role role;
};

namespace Wt {
namespace Dbo {

    // Traits tell Wt::Dbo how the C++ type maps onto the database (ID type, table name).
    template <>
    struct dbo_traits<User> : public dbo_default_traits {
        typedef std::string IdType;

        // We provide IDs manually (not auto-generated)
        static IdType invalidId() { return {}; }

        // Specify that we're using a natural key (the 'id' field in the class)
        static const char* surrogateIdField() { return nullptr; }

        // Physical table backing this entity.
        static const char* tableName() { return "users"; }
    };

} // namespace Dbo
} // namespace Wt

template <class Action>
void User::persist(Action& a)
{
    Wt::Dbo::id(a, id, "id");
    Wt::Dbo::field(a, name, "name");
    Wt::Dbo::field(a, email, "email");
    Wt::Dbo::field(a, passwordHash, "password_hash");
    Wt::Dbo::field(a, role, "role");
    Wt::Dbo::hasMany(a, certifications, Wt::Dbo::ManyToMany, "user_certifications");
    Wt::Dbo::hasOne(a, authInfo, "user"); // One-to-one relationship with AuthInfo (name must match AuthInfo's belongsTo which uses "user")
}

#endif /*USER_H*/
