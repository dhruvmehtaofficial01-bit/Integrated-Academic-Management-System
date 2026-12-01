# Integrated Academic Management System

A C Programming PBL project with an interactive web interface.

## Project contents
- `website/index.html` — supplied interactive Academic Register website.
- `c-source/academic_engine.c` — C engine embedded in the HTML, extracted as a standalone source file.

## Website
Open `website/index.html` in a browser. It includes Overview, Students, Subjects, C Lab, and Data tabs. Browser data is stored locally using localStorage.

## C program
The program uses structures, a union demonstration, arrays, pointers, recursion, dynamic memory allocation (`realloc` and `free`), and binary file storage.

Compile with GCC: `gcc c-source/academic_engine.c -o academic`
Run: `./academic` (Windows: `academic.exe`).

Review and test the code before submission.
