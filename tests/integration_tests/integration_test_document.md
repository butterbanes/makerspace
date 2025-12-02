# Makerspace Integration Test Document

## Test information

Date:

Tester(2):

Observer(s):

## Items tested

| Item Under Test                                                                                                                                     | Requirement ID | Test Result  | Notes                                              |
| --------------------------------------------------------------------------------------------------------------------------------------------------- | -------------- | ------------ | -------------------------------------------------- |
| User Authentication (email and password required to access system).                                                                                 | PF-1           | pass or fail | anything extra we need to know, especially if fail |
| User credential storage security (stored in database securely).                                                                                     | PF-2           |              |                                                    |
| User credential storage security (adheres to secure coding style guide).                                                                            | PF-2           |              |                                                    |
| User type Admin is available.                                                                                                                       | PF-3           |              |                                                    |
| User type Member is available.                                                                                                                      | PF-3           |              |                                                    |
| Admin user type can edit members, certifications, and equipment.                                                                                    | PF-3           |              |                                                    |
| Admin user type can add members, certifications, and equipment.                                                                                     | PF-3           |              |                                                    |
| Admin user type can delete members, certifications, and equipment.                                                                                  | PF-3           |              |                                                    |
| Member user type can view their own certification records.                                                                                          | PF-3           |              |                                                    |
| Member user type cannot edit, add, or delete members, certifications,<br>or equipment.                                                              | PF-3           |              |                                                    |
| Certifications that belong each user are stored.                                                                                                    | PF-4           |              |                                                    |
| Certifications for each user can be viewed by Admin user type.                                                                                      | PF-4           |              |                                                    |
| System is available through a web browser.                                                                                                          | PF-5           |              |                                                    |
| The application is developed with C++ and Wt framework.                                                                                             | PF-6           |              |                                                    |
| Invalid usernames and passwords prevent access to system.                                                                                           | PF-7           |              |                                                    |
| Data cannot be accessed by an unauthorized user.                                                                                                    | PF-7           |              |                                                    |
| Specific user data is available only to Admin user type and that specific<br>Member user type.                                                      | PF-8           |              |                                                    |
| Certifications that users have obtained are only visible to Admin user type<br>and that specific Member user type.                                  | PF-8           |              |                                                    |
| Only Admin user types are allowed to modify user and certification data.                                                                            | PF-8           |              |                                                    |
| Member record in database includes user id, name, user type (Admin<br>or Member), and list of certifications that belong to the member.             | PF-9           |              |                                                    |
| Admin record in database includes credentials, privileges for full system<br>access, user id, and user name.                                        | PF-10          |              |                                                    |
| Certification record in database includes certification name, equipment name tied to certification, and list of members who obtained certification. | PF-11          |              |                                                    |
| Equipment record in database includes equipment name, equipment<br>description, and list of members who are certified to use equipment.             | PF-12          |              |                                                    |
| Admin user type can search certificiations.                                                                                                         | PF-13          |              |                                                    |
| Admin user type can view specific certification name and list of members<br>who have obtained the certification.                                    | PF-13          |              |                                                    |
| Admin user type can search equipment.                                                                                                               | PF-14          |              |                                                    |
| Admin user type can view specific equipment name and list of members<br>who are allowed to use equipment.                                           | PF-14          |              |                                                    |
| No user type can print or export data in any format.                                                                                                | PF-15          |              |                                                    |
| Application adheres to WCAG v2.2 guidelines.                                                                                                        | NFR-01         |              |                                                    |
| Member user type data is inaccessible unless valid username and<br>password are entered.                                                            | NFR-02         |              |                                                    |
| Admin user type data is inaccessible unless valid username and password<br>are entered.                                                             | NFR-02         |              |                                                    |
| All application code conforms to WebKit Style Guide.                                                                                                | NFR-03         |              |                                                    |
| All application code conforms to OWASP Secure Coding Checklist.                                                                                     | NFR-04         |              |                                                    |

[Back](../README.md)
