#include "../include/certification.h"
/* RN certifcations are just stored in memory. NOT in database. */
Certification::Certification(const std::string& id, const std::string& name, const std::string& machineName)
{
    /* TODO: Implement string checking for provided args*/
    this->id = id;
    this->name = name;
    this->machineName = machineName;
}

const std::string& Certification::getId() const
{
    return this->id;
}

const std::string& Certification::getName() const
{
    return this->name;
}

const std::string& Certification::getMachineName() const
{
    return this->machineName;
}

void Certification::setName(const std::string& name)
{
    /* TODO: Implement string checking for argumented name param*/
    this->name = name;
}

void Certification::setMachineName(const std::string& machineName)
{
    /* TODO: Implement string checking for argumented machineName param*/
    this->machineName = machineName;
}
