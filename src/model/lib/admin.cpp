#include "../include/admin.h"

Admin::Admin(const std::string& id, const std::string& name, const std::string& email, Role& role)
    : User(id, name, email, role)
{
	role = Role::Admin;
	this->role = role;
    // intentionally left empty
}

void Admin::assignCertification(User& user, std::shared_ptr<Certification> cert)
{
    user.addCertification(cert);
}

void Admin::removeCertification(User& user, const std::string& certId)
{
    user.removeCertification(certId);
}

// Commented out so unit tests would run. Check admin_unit_tests.cpp for details.
/*
std::vector<std::shared_ptr<User>> Admin::listAllUsers() const
{
    return this->users;
}

std::vector<std::shared_ptr<Certification>> Admin::listAllCertifications() const
{
    return this->certifications;
}

// std::find is used incorrectly here; compiler threw errors
std::shared_ptr<User> Admin::findUserById(const std::string& id) const
{
    auto usersStartIt = this->users.begin();
    auto usersEndIt = this->users.end();
    auto userPosIt = std::find(usersStartIt, usersEndIt, id);
    std::shared_ptr<User> user = this->users.at(std::distance(usersStartIt, userPosIt));
    return user;
}

// std::find is used incorrectly here; compiler threw errors
std::shared_ptr<Certification> Admin::findCertificationById(const std::string& certId) const
{
    auto certificationsStartIt = this->certifications.begin();
    auto certificationsEndIt = this->certifications.end();
    auto certificationPosIt = std::find(certificationsStartIt, certificationsEndIt, certId);
    std::shared_ptr<Certification> cert = this->certifications.at(std::distance(certificationsStartIt, certificationPosIt));
    return cert;
}

std::vector<std::shared_ptr<User>> Admin::searchUsers(const std::string& query) const
{
    // TODO: confused on what the functionality of this is
}

std::shared_ptr<User> Admin::createUser(const std::string& name, const std::string& email, Role role = Role::Member)
{
    std::string newUserId = generateUID(); // TODO: implement generateUID()
    std::shared_ptr<User> newUser = std::make_shared<User>(User(newUserId, name, email, role));
    return newUser;
}

std::shared_ptr<Certification> Admin::createCertification(const std::string& name, const std::string& machineName)
{
    std::string newCertId = generateCID(); // TODO: implement generateCID()
    std::shared_ptr<Certification> newCert = std::make_shared<Certification>(Certification(newCertId, name, machineName));
    return newCert;
}

std::string Admin::generateUID()
{
    // TODO: fill this in
}

std::string Admin::generateCID()
{
    // TODO: fill this in
}
*/
