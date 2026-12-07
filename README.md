# Smart Answer Sheet Tracker

## Project Overview

The **Smart Answer Sheet Tracker** is a menu-driven C++ application designed to manage examination answer sheets efficiently. It helps an examination cell organize answer sheets into bundles, assign bundles to evaluators, return bundles, and transfer sheets between bundles.

The system uses Object-Oriented Programming (OOP) concepts and dynamic memory allocation to provide an organized and flexible management solution.

## Objectives

- Automatically distribute answer sheets into bundles.
- Maintain a maximum capacity of 50 sheets per bundle.
- Assign bundles to evaluators automatically.
- Track which evaluator has been assigned a particular bundle.
- Allow evaluators to return their assigned bundles.
- Transfer sheets between different bundles.
- Display the current status of all bundles.
- Handle errors using C++ exception handling.

## Features

### 1. Automatic Bundle Creation
- Users enter the total number of answer sheets.
- The system automatically calculates the required number of bundles.
- Each bundle can contain a maximum of 50 sheets.

### 2. Automatic Bundle Issuing
- Assigns the first available, unassigned bundle to an evaluator.
- Prevents an already assigned bundle from being issued again.

### 3. Bundle Return
- Evaluators can return their assigned bundles using their names.
- The system updates the bundle status after returning.

### 4. Sheet Transfer
- Transfers a specified number of sheets from one bundle to another.
- Checks available capacity before transferring.
- Prevents invalid transfers.

### 5. Bundle Status Display

Displays:
- Bundle ID
- Number of sheets
- Available space
- Assigned evaluator

### 6. Exception Handling

The application handles errors such as:
- Invalid sheet quantity
- Full bundle
- Already assigned bundle
- Unassigned bundle return
- Invalid bundle selection
- No available bundle

## Technologies Used

- Programming Language: C++
- Concepts: Object-Oriented Programming
- Memory Management: Dynamic Memory Allocation
- Exception Handling: try, catch, throw
- Libraries: iostream, string, stdexcept

## Project Structure

The project consists of four main classes:

### 1. Sheet Class
Represents an individual answer sheet and stores its unique ID.

### 2. Evaluator Class
Stores the name of the evaluator assigned to a bundle.

### 3. Bundle Class
Manages a collection of answer sheets. It provides functions for:
- Adding sheets
- Issuing bundles
- Returning bundles
- Transferring sheets
- Displaying bundle information

### 4. ExamCell Class
Acts as the main management system. It:
- Creates bundles dynamically.
- Distributes answer sheets automatically.
- Finds available bundles.
- Manages issuing and returning.
- Handles sheet transfers.
- Displays all bundle information.

## Application Menu

| Option | Function |
|---|---|
| 1 | Auto Issue Bundle |
| 2 | Return Bundle |
| 3 | Transfer Sheets |
| 4 | Display All Bundles |
| 5 | Exit System |

## Concepts Demonstrated

This project demonstrates the practical implementation of:

- Classes and Objects
- Encapsulation
- Constructors and Destructors
- Dynamic Memory Allocation (`new` and `delete`)
- Pointers
- Arrays of Objects
- Object Relationships
- Exception Handling
- Memory Management

## Future Improvements

- Add a graphical user interface (GUI).
- Store bundle records permanently using file handling.
- Add unique evaluator IDs.
- Generate examination sheet distribution reports.
- Add search and tracking functionality.
- Maintain a complete history of sheet transfers.

## Project Information

**Project Name:** Smart Answer Sheet Tracker

**Author:** Dhruv Jain

**Language:** C++

**Project Type:** Console-Based Application

**Domain:** Examination Management System
