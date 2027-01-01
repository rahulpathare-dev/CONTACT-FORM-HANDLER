# Contact Form Handler using C and MySQL

## 📌 Project Overview
A menu-driven Contact Form Management System developed using C programming and MySQL database. It allows users to store, view, search, update, and delete contact information.

## 🚀 Features
- Submit new contact details
- View all saved contacts
- Search contacts using ID
- Update existing contact information
- Delete contacts
- Count total contacts
- Input validation for name, email, and mobile number
- MySQL database connectivity

## 🛠️ Technologies Used
- C Programming
- MySQL Database
- MySQL C API

## 🗄️ Database Structure
**Database:** `contact_db`

**Table:** `contacts`

| Column | Data Type |
|---|---|
| id | INT (Primary Key) |
| name | VARCHAR(50) |
| email | VARCHAR(50) |
| mobile | VARCHAR(15) |
| subject | VARCHAR(100) |
| message | VARCHAR(200) |

## ⚙️ Requirements
- C Compiler
- MySQL Server
- MySQL C Connector / MySQL Development Library

## ▶️ How to Run

1. Install MySQL Server and configure the database.
2. Execute the SQL file (`contact.sql`).
3. Configure your MySQL connection credentials in the C program.
4. Compile the C program with the MySQL client library.
5. Run the compiled executable.

## 📂 Project Files
- `contact2.c` – Main C program
- `contact.sql` – Database and table creation script
- `README.md` – Project documentation

## 🎯 Learning Outcomes
- Practical implementation of C programming
- Database connectivity using MySQL C API
- CRUD operations
- Input validation
- SQL query execution

## 👨‍💻 Author
Created as a C Programming and Database Management project.
