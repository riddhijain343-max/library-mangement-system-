# Library Book Issue, Fine & Reservation Manager

## Project Overview

The **Library Book Issue, Fine & Reservation Manager** is a console-based application developed using C++. It is designed to manage library operations such as adding books, registering members, issuing and returning books, calculating late return fines, and reserving unavailable books.

The project demonstrates important Object-Oriented Programming (OOP) concepts and dynamic memory management in C++.

## Objectives

- To manage book and member records.
- To issue and return books efficiently.
- To calculate fines for late book returns.
- To manage book reservations on a first-request basis.
- To understand constructors, destructors, and deep copying.
- To implement dynamic memory allocation.
- To maintain book issue history using file handling.

## Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio Code / Code::Blocks
- **File Handling:** C++ File Streams

## Main Classes

### 1. Book Class
Stores book information, including:
- Book ID
- Book Name
- Availability Status
- Reservation List

### 2. Member Class
Manages library member information, including:
- Member ID
- Member Name
- Dynamically allocated issued-book list
- Maximum issue limit
- Total books issued

### 3. Library Class
Handles the main library operations, including:
- Adding and displaying books
- Registering members
- Issuing books
- Returning books
- Calculating fines
- Managing reservations
- Saving and displaying issue history

## C++ Concepts Implemented

1. Classes and Objects
2. Default Constructor
3. Parameterized Constructor
4. Copy Constructor
5. Deep Copy
6. Destructor
7. Dynamic Memory Allocation (`new` and `delete`)
8. Static Data Members
9. Constant Data Members
10. File Handling (`ifstream` and `ofstream`)
11. Vectors and Arrays

## Main Features

- Add new books to the library.
- Register new library members.
- Display available and issued books.
- Issue books to registered members.
- Return books and calculate late fines.
- Restrict members to a maximum of 3 issued books.
- Reserve books that are currently unavailable.
- Give reserved books to the first eligible requester.
- Display total books issued.
- Demonstrate deep copying of member objects.
- Save and view book issue and return history.

## Fine Calculation

The fine is calculated based on the number of late days.

**Formula:**

Fine = Number of Late Days × ₹5

For example, if a book is returned 4 days late:

Fine = 4 × 5 = ₹20

## How to Run the Project

### Step 1: Save the Code

Save the complete C++ program in a file named:

`library.cpp`

### Step 2: Compile the Program

Open the terminal and execute:

```bash
g++ library.cpp -o library
```

### Step 3: Run the Program

On Windows:

```bash
library.exe

