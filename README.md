# Bank-Management-System
Bank Account Management System using C, Structures and File Handling.
# Bank Account Management System

### A C Programming Project Using Structures and File Handling

---

## 1. Project Overview

The **Bank Account Management System** is a menu-driven application developed using the C programming language. The project is designed to perform basic banking operations, allowing users to create and manage customer accounts efficiently.

It uses structures to organise customer information and binary file handling to store account records permanently.

## 2. Project Aim

To develop a simple and efficient bank account management system using C programming, structures and file handling that enables users to create accounts, deposit money, withdraw money, transfer funds and check account balances.

## 3. Key Features

The application provides the following functionalities:

- **Account Creation:** Create new customer accounts with unique account numbers.
- **Money Deposit:** Deposit money into an existing account.
- **Money Withdrawal:** Withdraw money while checking the available balance.
- **Fund Transfer:** Transfer money between two registered accounts.
- **Balance Enquiry:** Retrieve and display the current account balance.
- **Account Display:** View the details of all registered accounts.

## 4. Technologies and Concepts Used

| Category | Technology |
|---|---|
| Programming Language | C |
| Development Environment | Code::Blocks |
| Data Organisation | Structures |
| Data Storage | Binary Files |
| File Operations | `fread()`, `fwrite()` |
| File Positioning | `fseek()`, `rewind()` |
| Program Organisation | Functions |
| Menu Handling | Switch Statement |

## 5. Project Structure

```text
Bank-Management-System/
│
├── main.c
├── BANK MANAGEMENT SYSTEM.cbp
├── README.md
└── bank.dat (generated at runtime)
```

## 6. Application Workflow

1. Launch the application.
2. Select the required operation from the main menu.
3. Enter the necessary account details.
4. The system validates the requested operation.
5. Account information is updated and stored in the binary file.
6. The user can continue performing banking operations until choosing to exit.

## 7. How to Run the Project

1. Clone or download this repository.
2. Open the `.cbp` project file using Code::Blocks.
3. Build the project.
4. Run the application using the **Build and Run (F9)** option.
5. Select the required banking operation from the menu.

**Note:** The `bank.dat` file is automatically created when account records are stored. It maintains account information between program executions.

## 8. Learning Outcomes

Through this project, the following programming concepts are demonstrated:

- Implementation of structures in C.
- Understanding and application of functions.
- Reading and writing records using binary files.
- Updating existing records using file positioning functions.
- Applying conditional statements and loops.
- Developing a menu-driven application.

## 9. Future Enhancements

The project can be extended with additional features such as:

- Customer authentication and password protection.
- Transaction history and statement generation.
- Account modification and deletion.
- Improved input validation.
- A graphical user interface.

## 10. Conclusion

The Bank Account Management System demonstrates the practical application of C programming concepts, particularly structures and file handling. It provides a foundation for understanding how customer records and basic banking operations can be managed through a menu-driven application.

---

**Project Category:** Academic Mini Project  
**Domain:** C Programming  
**IDE:** Code::Blocks
