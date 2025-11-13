#include "../include/user.h"

User::User(const std::string& id, const std::string& name, const std::string& email, Role role = Role::Member)
{
    this->id = id;
    this->name = name;
    this->email = email;
    this->role = role;
}

const std::string& User::getId() const
{
    return this->id;
}

const std::string& User::getName() const
{
    return this->name;
}

const std::string& User::getEmail() const
{
    return this->email;
}

const std::string& User::getPassword() const
{
    return this->passwordHash;
}

const bool User::isAdmin() const
{
    if (this->role == Role::Admin)
    {
        return true;
    }
    return false;
}

const std::vector<std::shared_ptr<Certification>>& User::getCertifications() const
{
    return this->certifications;
}

void User::setName(const std::string& name)
{
    this->name = name;
}

void User::setEmail(const std::string& email)
{
    this->email = email;
}

void User::setPassword(const std::string& passwordHash)
{
    this->passwordHash = passwordHash;
}

void User::addCertification(std::shared_ptr<Certification> cert)
{
    this->certifications.push_back(cert);
}

void User::removeCertification(const std::string& certId)
{
    for (auto it = this->certifications.begin(); it != this->certifications.end(); )
    {
        if ((*it)->getId() == certId)
        {
            it = this->certifications.erase(it);  // erase returns next valid iterator
        }
        else
        {
            ++it;  // only increment if we didn't erase
        }
    }

}

bool User::hasCertification(const std::string& certId) const
{
    auto certStartIt = this->certifications.begin();
    auto certEndIt = this->certifications.end();

    for(auto it : this->certifications)
    {
        if (it->getId() == certId)
        {
            return true;
        }
    }

    return false;
}

bool User::verifyPassword(const std::string& passwordHash) const
{
    return this->passwordHash == passwordHash;
}
