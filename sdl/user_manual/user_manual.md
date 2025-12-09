# User Manual: Makerspace

##### Document Version: 1.0
##### Date: December 4, 2025
##### Prepared by: Ethan Smith
##### [GitHub Repository](https://cs.csis.work:4455/Makerspace_Tracker/maker)

## 1. Introduction

### 1.1 Purpose of this Manual

This document serves as a comprehensive guide for users and administrators of the Makerspace application. It covers initial system requirements, installation procedures, core functionalities, and troubleshooting guidelines. The goal is to enable a new user to successfully set up, run, and utilize the application without developer assistance.

### 1.2 Project Overview

This software system will be a training certification for members of a makerspace. This system will be designed to allow administrators to add, edit, and delete users and equipment, as well as to monitor and manage the certifications associated with each. This system will also allow users to view their own certifications. By establishing this system environment, administrators will be able to easily identify which employees are eligible to work on each piece of equipment.

This system will allow for a more concise and easily accessible user experience for both administrators and other employee users. More specifically, this system is built to manage employee certifications and confirm which employees are eligible to which pieces of equipment, not provide certifications or determine equipment status.

This Makerspace Members Skills Tracker system shall **track**, **maintain** and **obtain training certifications** for ***members of a maker space***. It shall *allow administrators* to **add**, **edit**, and **delete** ***both users and equipment***, and monitor the certifications associated with each. The system shall also **allow employees to see the certifications to which they are entitled based on each piece of equipment**.

## 2. System Requirements and Setup

This section details everything required to run the application outside of the core source code.

### 2.1 Hardware Requirements

Disk Space: < 5MB

### 2.2 Software Requirements

Operating System: OpenBSD

Database: SQLite

Web Browser: Chrome, Firefox (unstable)

### 2.3 Installation Guide

Clone the Repository:
```sh
git clone [_gitea@cs.csis.work:Makerspace_Tracker/maker.git] makerspace.repo
cd [makerspace.repo] 
```
#### 2.3.1 Install Dependencies:

**NOTE**: in an actual production scene of this application, the user's would not install anything themselves as the app would be hosted by the company leading it, so all the user's would have to have is a [browser that supports it](#2.2-software-requirements)

##### Make (Windows)
```sh
winget install GnuWin32.Make
```

##### Make (Linux)
```sh
sudo apt install make
```

##### Make (OpenBSD)
*comes pre-installed*

##### MSYS2 (Windows C/C++ Compilers)
[How To Install C/C++ on Windows](https://www.freecodecamp.org/news/how-to-install-c-and-cpp-compiler-on-windows/)

##### GCC (Linux/OpenBSD C/C++ Compilers)
###### Ubuntu (Linux)
```sh
sudo apt install build-essentials
```
###### Red Hat/Fedora-based (Linux)
```sh
sudo yum group install "Development Tools"
```
```sh
sudo dnf group install "Development Tools"
```
###### OpenBSD
**NOTE**: OpenBSD typically comes with clang pre-installed, check with ```clang --version```
```sh
doas pkg_add gcc g++
```
###### Verify Installation
```sh
gcc --version
```
##### SQLite
###### Windows
[How To Install SQLite3 on Windows](https://dev.to/dendihandian/installing-sqlite3-in-windows-44eb)
###### Ubuntu/Red-Hat/Fedora
Ubuntu:
```sh
sudo apt install sqlite3
```
Red Hat/Fedora-based:
```sh
sudo yum install sqlite3
sudo dnf install sqlite3
```
###### OpenBSD
```sh
doas pkg_add sqlite3
```

#### 2.3.2 Database Setup:

Nothing to setup -- it's a simple sqlite .db file

#### 2.3.3 Running the Application:
##### Start The Application
```sh
cd makerspace.repo/src/view
make start
```

##### Stopping The Application
```sh
make stop
```
## 3. Core Functionality and Workflow

Below are images of how the pages of the application are laid out:
![login_page](./images/login_page.png)
![registration_page](./images/register_page.png)
![user_page](./images/user_page.png)
![admin_page](./images/admin_page.png)
![admin_page_with_certs](./images/admin_page_with_certs.png)

### 3.1 Account Creation and Login

#### 3.1.1 Registration
1. Navigate to the path of which the application is being hosted, this leads you to the initial login page
2. Click "Register"
3. Input the respective information required of you
4. Click "Register" at the bottom of the form

#### 3.1.2 Login
1. Input username
2. Input password
    1. Optional: Click "Remember Me" to have the site remember your login info for two weeks
3. Click "Login"

## 4. Troubleshooting and FAQ

### 4.1 Common Errors

* sometimes when on the registration page, going from "password" to "confirm password" can reset the cursor

### 4.2 Frequently Asked Questions (FAQ)

Q: How do I reset my password?

A: You don't.

Q: Can I use a mobile device?

A: Kind of, the formatting of the site isn't fitted for mobile devices but, if your mobile browser supports it, you can [enable Desktop View](https://www.makeuseof.com/how-to-view-desktop-version-of-any-site-on-mobile/)

## 5. Maintenance and Support

For all maintenance and support, please send all inquiries [Dr. James A. Jerkins](https://buildingthepride.com/faculty/jajerkins/)

### 5.1 Project Architecture

#### Architectural Design
The primary design philosophy of the Makerspace Member Skills Tracker is to follow the Model-View-Controller (MVC) architecture. 
The end user's web browser will host the view components from Wt while the server processes the data through the controllers into the data models. 
The data will utilize a single database with two tables to store the user and certification data. The internal relationships can be seen [here](./images/Architecture.png)

### 5.2 Decomposition Description
For the purposes of this system, the model and controller components have been combined into objects for improved modularity and maintainability. 
The breakdown of this new system can be seen in [here](./images/Class_Diagram.png)

### 5.3 Design Rationale
Using object-oriented architecture allows us to create non-linear workflows and organized business logic for separation of concern and implementation details are abstracted away. Making the system reusable, safe, and clean.
The object-oriented architecture also allows for modularity and provides clear mapping since our system is based on a real-world problem. It provides us with encapsulation to make system access more concise and straightforward.

### 5.4 Architecture Resources

Frontend: [C++/Wt](https://www.webtoolkit.eu/wt)

Backend: [C++](https://cplusplus.com/)

Database: [SQLite3](https://sqlite.org/)

### 5.5 Codebase Structure

* makerspace.repo/
    * sdl/
        * SDD/
            * images/
            * *includes README.md as well as respective .pdf and .tex files for our Software Design Document*
        * SRS/
            * *includes README.me as well as respective .pdf and .tex files for out Software Requirements Specifications*
        * TMM/
            * *list of all available pdfs regarding meeting minutes*
        * TWL/
            * *user-level pdfs containing work logs*
        * *includes README.md with links to all major documents*
    * src/
        * libs/
            * witty/
        * view/
            * view/
                * *contains admin and user-level code for webpages*
            * *contains primary Makefile to run application along with additional supporting code*
        * model/
            * include/
                * *contains header files regarding entities used in the system*
            * lib/
                * *contains implementation files regarding entities used in the system*
    * tests/
        * integration_tests/
            * nfr02_data_inaccessibility/
            * pf13_pf14_admin_search/
            * pf1_authentication/
            * pf2_credential_security/
            * pf3_user_types_permissions/
            * pf4_certifications/
            * pf7_invalid_credentials/
            * pf8_data_access_control/
            * pf9_to_pf12_record_structure/
        * unit_tests/
            * model_unit_tests/
                * admin_unit_tests/
                * authSession_unit_tests/
                * cert_unit_tests/
                * database_unit_tests/
                * user_unit_tests/
            * view_unit_tests/
                * adminView_unit_tests/
                * auth_widget_unit_tests/
                * makerspace_unit_tests/
                * registWidget_unit_tests/
                * userDetailsModel_unit_tests/
                * userView_unit_tests/
