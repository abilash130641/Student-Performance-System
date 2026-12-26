# Student-Performance-System
"Menu-driven C program to manage student marks, grades and class topper using structures, unions and file handling"
Student Performance Analysis and Management System
A simple menu-driven C program to store student records, calculate marks and grades, find the class topper and save the records in a file.
Problem Statement
Develop a C application to maintain student academic records, calculate subject-wise marks, determine grades, identify class toppers and generate performance reports.
Features
Add a student: register number, name, department, marks in 3 subjects
Student ID stored as Aadhaar reference or college ID (using a union)
Total, average and grade are calculated automatically
Grades: A (90+), B (75+), C (60+), D (40+), F (below 40, fail)
Show the result of all students
Find the class topper (highest total)
Save records to a file and load them back
C Concepts Used
Concept	Where it is used
Arrays	`marks\[SUB]` and `students\[MAX]`
Functions	`addStudent()`, `calculateGrade()`, `displayResult()`, `findTopper()`
Pointers	records are passed as `struct Student \*`
Structures	`struct Student` (reg no, name, dept, marks)
Union	`union Id` (Aadhaar or college ID)
File pointers	`FILE \*fp` with `fopen`, `fwrite`, `fread`, `fclose`
static	`static int count` (number of students)
register	loop counters like `register int i`
auto	`auto int sum` in `calculateGrade()`
extern	`extern int passMark` (shared pass mark)
How to Compile and Run
```bash
gcc student\_performance.c -o student\_performance
./student\_performance          # Linux / Mac
student\_performance.exe        # Windows
```
Records are saved in `students.dat` in the same folder (menu option 4).
Menu
```
1. Add student
2. Show all results
3. Find topper
4. Save to file
5. Load from file
0. Exit
```
Algorithm
Start and show the menu
Read the choice
Add student: read details, then calculate total, average and grade
Show results: display every student
Topper: compare totals and display the highest
Save / Load: write or read all records using a file
Repeat until the choice is 0, then stop
Flowchart
```mermaid
flowchart TD
    A(\[Start]) --> B\[Show menu and read choice]
    B --> C{Choice?}
    C -- 1 --> D\[addStudent] --> E\[calculateGrade] --> B
    C -- 2 --> F\[displayResult for all] --> B
    C -- 3 --> G\[findTopper] --> B
    C -- 4 --> H\[Save to file] --> B
    C -- 5 --> I\[Load from file] --> B
    C -- 0 --> J(\[Stop])
```
Screenshots
Put your output screenshots in the `screenshots/` folder:
![Menu](screenshots/menu.png)
![Result](screenshots/result.png)
![Topper](screenshots/topper.png)
Team
Name	Module
ABILASH S	Input and ID (`addStudent`, union)
ADHITYA PRABHU HEMAPRASATH	Grading and topper (`calculateGrade`, `findTopper`)
AJAI M	File handling (save / load)
A AJAY	Display, README, PPT, testing (`displayResult`)
