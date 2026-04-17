Markdown

# 📚 Advanced Library Management System

A high-performance, console-based Library Management System built with **C++**. This project demonstrates complex relationships between entities, automated data indexing, and strict business logic constraints.

## 🌟 Key Features

-   **Multi-Tiered Cataloging**: Books are organized by a unique composite key: `PublisherID - SubjectID - BookID`.
-   **Automated ID Management**: 
    -   **Students**: Auto-incrementing unique IDs.
    -   **Books**: Smart ID generation based on the specific Publisher and Subject combination.
-   **Strict Business Logic**:
    -   **Issue Limits**: Students are restricted to a maximum of 3 active book issues.
    -   **Inventory Tracking**: Real-time availability checks (prevents issuing books with 0 copies).
    -   **Date Validation**: Logical checks to ensure return dates are chronologically after issue dates.
-   **Integrity Protection**: Prevents deletion of Publishers, Subjects, or Students if they are currently linked to active records.

## 🛠️ Technical Architecture

The system is built using **Object-Oriented Programming (OOP)** principles:

| Class | Responsibility |
| :--- | :--- |
| `Publisher` | Manages vendor information and branding. |
| `Subject` | Categorizes books by academic semester and credit hours. |
| `Student` | Handles member registration and auto-ID generation. |
| `Book` | Manages titles and physical inventory counts. |
| `BookIssue` | Records loan transactions and timestamps. |
| `BookReturn` | Validates and closes the book loan lifecycle. |

## 🚀 Getting Started

### Prerequisites
-   Any C++ compiler (GCC/G++, Clang, or MSVC).
-   C++11 or higher recommended.

### Compilation
Open your terminal and run:
```bash
g++ main.cpp -o library_system

Execution
Bash

./library_system

📋 Usage Guide

    Initialize: Start by adding a Publisher and a Subject.

    Add Books: Use the IDs from Step 1 to add books to the inventory.

    Register Students: Create student profiles (IDs will be generated automatically).

    Issue/Return: Manage the flow of books. The system will automatically block issues if the student has too many books or the shelf is empty.

📊 Data Logic Example

The system uses a custom parseDate() function to convert strings like 15/04/2026 into comparable integers (20260415). This ensures that:

    Returns cannot happen before the issue date.

    The system maintains chronological integrity without external libraries.

🤝 Contributing

Feel free to fork this repository and add features like File Persistence or a Search by Title algorithm!

Developed by h0za1fa
