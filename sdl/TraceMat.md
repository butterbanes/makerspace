## 📋 Requirements Verification Matrix

| Req. ID | Design Comp. | Methods Attributes | Verification Method |
| :---: | :---: | :--- | :--- |
| **PF-1** | User | passwordHash, email, verifyPassword() | Testing the login flow/process |
| **PF-2** | User | passwordHash, setPassword() | Code review, security audits |
| **PF-3** | User, Admin | role (Role enum: Member or Admin) (Admin inherits from User) | Access control testing |
| **PF-4** | User, Certification, Admin | certifications (User), addCertifications(), getCertifications(), hasCertifications() | DB queries, UI testing |
| **PF-5** | View Components (Wt) | N/A - purely viewing | Browser compatibility testing |
| **PF-6** | All Components | All classes/methods | Build verification |
| **PF-7** | User, Admin, DB | verifyPassword(), role-based methods | Security testing, pen-testing |
| **PF-8** | User, Admin | Role enforcement from Admin methods | Access control testing |
| **PF-9** | User | id, name, role, certifications, email | Data validation testing |
| **PF-10** | Admin | id, name, email (all inherit from User) | Data validation testing |
| **PF-11** | Certification | id, name, machineName, getName(), getMachineName() | Data validation testing |
| **PF-12** | Certification (corresponds to equipment) | machineName, setMachineName() | Data validation testing |
| **PF-13** | Admin | findCertificationById(), listAllCertifications() | Search functionality testing |
| **PF-14** | Admin | searchUsers(), findUserById(), listAllUsers() | Search functionality testing |
| **PF-15** | View Components | N/A - user interface restriction | UI/feature testing |
| **NFR-01** | View Components (Wt) | All UI elements | Accessibility testing, WCAG audit |
| **NFR-02** | User, Admin | verifyPassword(), role checks in Admin methods | Security testing, Auth testing |
| **NFR-03** | All Components | All Code | Code review (clang-format), static analysis |
| **NFR-04** | All Components | Password handling, data validation (mainly using Wt) | Security code review, OWASP compliance check |
