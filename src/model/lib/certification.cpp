#include "../include/certification.h"

Certification::Certification(const std::string& id, const std::string& name, const std::string& machineName)
{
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
    this->name = name;
}

void Certification::setMachineName(const std::string& machineName)
{
    this->machineName = machineName;
}
