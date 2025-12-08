# Makerspace Integration Test Document

## Test information

Date: 12/7/2025

Tester: Ethan Smith

Observer(s): Lydia Sparks, Zola Rose, Kori Gray, and Micah Parris

Notes: Automated tests were written by Daniel Puckett.

## Items tested

| Item Under Test                                                                                                                                     | Requirement ID | Test Result | Automated Tests                                |
| --------------------------------------------------------------------------------------------------------------------------------------------------- | -------------- | ----------- | ---------------------------------------------- |
| User Authentication (email and password required to access system).                                                                                 | PF-1           | pass        | [PF-1 Tests](./pf1_authentication/)            |
| User credential storage security (stored in database securely).                                                                                     | PF-2           | pass        | [PF-2 Tests](./pf2_credential_security/)       |
| User credential storage security (adheres to secure coding style guide).                                                                            | PF-2           | pass        | [PF-2 Tests](./pf2_credential_security/)       |
| User type Admin is available.                                                                                                                       | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| User type Member is available.                                                                                                                      | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| Admin user type can edit members, certifications, and equipment.                                                                                    | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| Admin user type can add members, certifications, and equipment.                                                                                     | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| Admin user type can delete members, certifications, and equipment.                                                                                  | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| Member user type can view their own certification records.                                                                                          | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| Member user type cannot edit, add, or delete members, certifications,<br>or equipment.                                                              | PF-3           | pass        | [PF-3 Tests](./pf3_user_types_permissions/)    |
| Certifications that belong each user are stored.                                                                                                    | PF-4           | pass        | [PF-4 Tests](./pf4_certifications/)            |
| Certifications for each user can be viewed by Admin user type.                                                                                      | PF-4           | pass        | [PF-4 Tests](./pf4_certifications/)            |
| System is available through a web browser.                                                                                                          | PF-5           | pass        | N/A; manually tested                           |
| The application is developed with C++ and Wt framework.                                                                                             | PF-6           | pass        | N/A; manually tested                           |
| Invalid usernames and passwords prevent access to system.                                                                                           | PF-7           | pass        | [PF-7 Tests](./pf7_invalid_credentials/)       |
| Data cannot be accessed by an unauthorized user.                                                                                                    | PF-7           | pass        | [PF-7 Tests](./pf7_invalid_credentials/)       |
| Specific user data is available only to Admin user type and that specific<br>Member user type.                                                      | PF-8           | pass        | [PF-8 Tests](./pf8_data_access_control/)       |
| Certifications that users have obtained are only visible to Admin user type<br>and that specific Member user type.                                  | PF-8           | pass        | [PF-8 Tests](./pf8_data_access_control/)       |
| Only Admin user types are allowed to modify user and certification data.                                                                            | PF-8           | pass        | [PF-8 Tests](./pf8_data_access_control/)       |
| Member record in database includes user id, name, user type (Admin<br>or Member), and list of certifications that belong to the member.             | PF-9           | pass        | [PF-9 Tests](./pf9_to_pf12_record_structure/)  |
| Admin record in database includes credentials, privileges for full system<br>access, user id, and user name.                                        | PF-10          | pass        | [PF-10 Tests](./pf9_to_pf12_record_structure/) |
| Certification record in database includes certification name, equipment name tied to certification, and list of members who obtained certification. | PF-11          | pass        | [PF-11 Tests](./pf9_to_pf12_record_structure/) |
| Equipment record in database includes equipment name, equipment<br>description, and list of members who are certified to use equipment.             | PF-12          | pass        | [PF-12 Tests](./pf9_to_pf12_record_structure/) |
| Admin user type can search certificiations.                                                                                                         | PF-13          | pass        | [PF-13 Tests](./pf13_pf14_admin_search/)       |
| Admin user type can view specific certification name and list of members<br>who have obtained the certification.                                    | PF-13          | pass        | [PF-13 Tests](./pf13_pf14_admin_search/)       |
| Admin user type can search equipment.                                                                                                               | PF-14          | pass        | [PF-14 Tests](./pf13_pf14_admin_search/)       |
| Admin user type can view specific equipment name and list of members<br>who are allowed to use equipment.                                           | PF-14          | pass        | [PF-14 Tests](./pf13_pf14_admin_search/)       |
| No user type can print or export data in any format.                                                                                                | PF-15          | pass        | N/A; manually tested                           |
| Application adheres to WCAG v2.2 guidelines.                                                                                                        | NFR-01         | pass        | N/A; manually tested                           |
| Member user type data is inaccessible unless valid username and<br>password are entered.                                                            | NFR-02         | pass        | [NFR-02 Tests](./nfr02_data_inaccessibility/)  |
| Admin user type data is inaccessible unless valid username and password<br>are entered.                                                             | NFR-02         | pass        | [NFR-02 Tests](./nfr02_data_inaccessibility/)  |
| All application code conforms to WebKit Style Guide.                                                                                                | NFR-03         | pass        | N/A; manually tested                           |
| All application code conforms to OWASP Secure Coding Checklist.                                                                                     | NFR-04         | pass        | N/A; manually tested                           |

[Back](../README.md)
