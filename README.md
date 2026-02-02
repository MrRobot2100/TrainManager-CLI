# TrainManager - Railway Reservation System 🚂🎫

## Overview

This project is a robust **Console-Based Management System** developed in **C** for the **Algorithms and Data Structures** course. It simulates a dynamic railway network, allowing the management of trains, carriages, and passengers with real-time seat allocation.

The system demonstrates mastery of low-level memory management and core Computer Science concepts, including **Linked Lists**, **Dynamic Memory Allocation**, and **File I/O**, wrapped in an interactive Command Line Interface (CLI).

## ⚙️ Key Features

### Advanced Data Structures
* **Nested Linked Lists:** A complex hierarchy of structs (`Train` -> `Car` -> `Passenger`) allowing for infinite expansion of the network without fixed-size array limitations.
* **Dynamic Memory Management:** Full usage of `malloc` and `free` to allocate trains and passengers at runtime, ensuring efficient memory usage.

### Data Persistence & Serialization
* **Custom Text Parser:** Implements a robust loading algorithm (`load_trains`) that reads structured data (`TRAIN|...`, `CAR|...`) from text files, reconstructing the entire linked list state upon startup.
* **State Preservation:** Automatically saves the current state of the network (including new reservations and modifications) back to `trains.txt` upon exit.

### Robust Logic & Validation
* **Smart Seat Layout:** Visual representation of carriage seating (Matrix view), allowing users to choose specific seats or rely on an automatic random assignment algorithm.
* **Input Validation:** Secure handling of user inputs using `fgets` and buffer cleaning to prevent overflow and endless loops common in C `scanf` usage.
* **Search Algorithms:** Efficient traversal of linked lists to locate specific trains, carriages, or passengers for modification.

## 🛠️ Tech Stack

* **Language:** C (C99 Standard or higher)
* **Concepts:** Pointers, Structs, Linked Lists, Recursion, File Manipulation.
* **Tools:** GCC Compiler, VS Code, Git.

## 🚀 How to Run

### 1. Compile the Project
Navigate to the root folder of the project. Since the files are in the `src` folder, use the following command to compile and link all dependencies:

```bash
gcc src/main.c src/train.c src/ui.c -o bin/train_system