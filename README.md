# Banking Management System

A console-based Banking Management System developed in **C++** using **Object-Oriented Programming (OOP)** principles.

The project simulates the core functionality of a banking system, including client management, user authentication, transactions, currency exchange, and ATM operations. Data is stored using text files, making the project self-contained without requiring a database server.

## Features

### User Management
- Secure login system
- User account management
- Permission-based access control
- Login history

### Client Management
- Add new clients
- Update client information
- Delete clients
- Search for clients
- View all clients

### Banking Operations
- Deposit money
- Withdraw money
- Transfer money between clients
- View account balances

### Transaction System
- Complete transaction log
- Transfer log
- Transaction history

### Currency Exchange
- View available currencies
- Update exchange rates
- Currency conversion calculator

### ATM Simulation
- Deposit
- Withdraw
- Balance inquiry

## Data Storage

This project uses **text files as a lightweight database**.

Data is stored using custom separators to serialize objects into text files. The application loads the data into memory, performs the requested operations, and saves the updated data back to the files.

## Object-Oriented Concepts Used

- Classes and Objects
- Encapsulation
- Inheritance
- Composition
- Static member functions
- File handling
- Data validation
- Modular design

## Technologies

- C++
- Visual Studio
- Standard Template Library (STL)
- File I/O

## Project Structure

```
src/        -> Source files
include/    -> Header files
DataBase/   -> Text files used as the database
```

## Building the Project

1. Open `oopProjects.sln` in Visual Studio.
2. Build the solution.
3. Run the project.

## Future Improvements

- Replace the text-file database with SQLite or another relational database.
- Encrypt stored passwords.
- Improve error handling.
- Add unit tests.
- Develop a graphical user interface.

## Author

Mohammed Banikhaled
