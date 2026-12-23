# Student Management System

A beginner-friendly console application written in C to manage student records.

## Features

- Add a student with a unique ID, full name, class, and GPA.
- Display all student records.
- Search for a student by ID.
- Update student information.
- Delete a student record.
- Save and load records using a local text file (`students.txt`).
- Validate integer input and GPA values (0.0–4.0).

## Technologies

- C
- Structures (`struct`)
- Arrays
- Functions
- File handling (`fopen`, `fscanf`, `fprintf`)
- Basic input validation

## How to compile and run

Make sure GCC is installed.

```bash
gcc -Wall -Wextra -std=c11 main.c -o student_management
./student_management
```

On Windows:

```bash
gcc -Wall -Wextra -std=c11 main.c -o student_management.exe
student_management.exe
```

The program creates `students.txt` in the current working directory when records are saved. Keep this file if you want to retain your student data.

## Data format

Each record is stored as:

```text
ID|Full name|Class|GPA
```

## Notes

This is a learning project. It stores data locally in a text file and is intended for small practice datasets.
