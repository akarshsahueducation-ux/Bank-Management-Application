# Bank Management Application

A console-based Bank Management Application developed in C++. This program simulates core banking operations using object-oriented programming concepts and file handling for persistent data storage.

## Features

- Create new bank account (Saving / Current)
- Deposit money
- Withdraw money (with balance checks)
- Check account balance
- Display all accounts
- Table view of all accounts
- Modify account details
- Delete account
- Data stored securely in a binary file

## OOP Concepts Used

- **Class & Object:** `Account` class with private data members and public member functions
- **Encapsulation:** Data members are private, accessed only through member functions
- **Constructor:** Default constructor to initialize account data
- **Member Functions:** Functions for deposit, withdraw, display, modify, etc.

## How to Compile and Run

```bash
g++ bank.cpp -o bank
./bank
```

## Requirements

- C++ compiler (g++ recommended)
- Any terminal/console

## Menu Options

1. **Create New Account** - Open a new saving or current account
2. **Deposit Money** - Deposit amount into an account
3. **Withdraw Money** - Withdraw amount from an account
4. **Check Balance** - View balance of an account
5. **Display All Accounts** - Show all account details
6. **Show Table View** - View accounts in formatted table
7. **Modify Account** - Update account holder details
8. **Delete Account** - Close an account
9. **Exit** - Close the application

## Technologies Used

- C++
- Object-Oriented Programming (Classes, Encapsulation)
- File Handling (Binary I/O)
- Console-based UI

## Author

Developed as part of internship project at Thiranex.
