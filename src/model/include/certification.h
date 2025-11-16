#ifndef CERTIFICATION_H
#define CERTIFICATION_H

#include <cstdint>
#include <string>

#include <Wt/Dbo/Dbo.h>

class Certification {
public:
    // Default constructor for Wt::Dbo's which run "SELECT * FROM certifications"
    Certification() = default;
    
    Certification(const std::string&, const std::string&, const std::string&);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getMachineName() const;

    void setName(const std::string&);
    void setMachineName(const std::string&);

    template<class Action>
    void persist(Action& a);

private:
    friend class Wt::Dbo::access;

    std::string id;
    std::string name;
    std::string machineName;
};

namespace Wt {
namespace Dbo {

// Traits inform Wt::Dbo how this class maps to a table and which ID strategy it uses.
template<>
struct dbo_traits<Certification> : public dbo_default_traits {
    // Persisted as UUID strings; we supply IDs manually so no surrogate/generator.
    typedef std::string IdType;

    static const bool usesSurrogateId = false;
    static const bool useIdGenerator = false;

    static IdType invalidId() { return {}; }
    // Physical table backing this entity.
    static const char* tableName() { return "certifications"; }
};

} // namespace Dbo
} // namespace Wt

template<class Action>
void Certification::persist(Action& a)
{
    Wt::Dbo::id(a, id, "id");
    Wt::Dbo::field(a, name, "name");
    Wt::Dbo::field(a, machineName, "machine_name");
}

#endif /*CERTIFICATION_H*/
