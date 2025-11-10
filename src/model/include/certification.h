#ifndef CERTIFICATION_H
#define CERTIFICATION_H

#include <cstdint>
#include <string>

class Certification
{
    public:
        Certification(const std::string&, const std::string&, const std::string&);
        
        const std::string& getId() const;
        const std::string& getName() const;
        const std::string& getMachineName() const;

        void setName(const std::string&);
        void setMachineName(const std::string&);

    private:
        std::string id;
        std::string name;
        std::string machineName;
};

#endif /*CERTIFICATION_H*/
