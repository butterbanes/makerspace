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

// commented out so unit tests would run; compiler had issues with using std::find
/*
void User::removeCertification(const std::string& certId)
{
    // find the vector position of the certId and erase
    auto certStartIt = this->certifications.begin();
    auto certEndIt = this->certifications.end();
    this->certifications.erase(std::find(certStartIt, certEndIt, certId));
}
*/

// commented out so unit tests would run; compiler had issues with using std::find
/*
bool User::hasCertification(const std::string& certId) const
{
    auto certStartIt = this->certifications.begin();
    auto certEndIt = this->certifications.end();

    // std::find returns iterator to end of vector if item DNE
    if (std::find(certStartIt, certEndIt, certId) == certEndIt) {
        return false;
    }

    return true;
}
*/

bool User::verifyPassword(const std::string& passwordHash) const
{
    return this->passwordHash == passwordHash;
}
