## In-Memory File System Simulator

## Project Overview

This project is a simple In-Memory File System Simulator implemented in C++. It simulates basic file system operations without using the actual operating system file system.

The project uses an Object-Oriented Programming (OOP) approach to represent files and directories and manage them through a command-based interface.

## Features

* Create files and directories.
* Read file content.
* Write content to files at specific offsets.
* Rename files and directories.
* Delete files and empty directories.
* List directory contents.
* Display file and directory information.
* Support read-only files.
* Validate paths, names, and operations.

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* C++20

## Project Structure

* ConsoleUI: Handles user interaction.
* Command: Contains the commands and command runner.
* Model: Contains the file system, files, and directories.
* Result: Handles operation results.

## Build Instructions

Make sure you have a C++ compiler that supports C++20 and std::format.

Compile the project using:

```bash

g++ -std=c++20 -I. -o fs_simulator main.cpp */*.cpp */*/*.cpp

```

## Run Instructions

After successful compilation, run:

./fs_simulator

## Notes

* The file system is stored entirely in memory.
* All files and directories start from an empty root directory (/).
* Data is not saved after the program terminates.

## Class Diagram

The following diagram illustrates the main classes
and their relationships in the project.

![Class Diagram](class-diagram.png)
