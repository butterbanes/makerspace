#include "../include/user.h"

User::User(const std::string& id, const std::string& name, const std::string& email, Role role)
    : id(id)
    , name(name)
    , email(email)
{
    if (role == Role::Admin) {
        this->role = Role::Admin;
    } else {
        this->role = Role::Member;
    }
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
    return (this->role == Role::Admin);
}

const Wt::Dbo::collection<Wt::Dbo::ptr<Certification>>& User::getCertifications() const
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

void User::addCertification(Wt::Dbo::ptr<Certification> cert)
{
    this->certifications.insert(cert);
}

void User::removeCertification(const std::string& certId)
{
    for (auto it = this->certifications.begin(); it != this->certifications.end(); ++it) {
        if ((*it)->getId() == certId) {
            this->certifications.erase(*it);
            break;
        }
    }
}

bool User::hasCertification(const std::string& certId) const
{
    for (auto it : this->certifications) {
        if (it->getId() == certId) {
            return true;
        }
    }
    return false;
}

bool User::verifyPassword(const std::string& passwordHash) const
{
    return this->passwordHash == passwordHash;
}
