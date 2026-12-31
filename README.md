Smart Exam And Management System

A console application written in C++ for managing students, teachers, courses and exams. Teachers create exams, students take them, and the program marks the answers automatically.
This is a Programming II course project.

Features

Administrator
- Register, view, search, update and delete students and teachers
- Add, view, update and delete courses
- View a system repor
Teacher
- Create, view and delete own exams
- Add, view and delete Multiple Choice and True/False questions
- View students' results
Student
- Take each exam once
- View own scores and percentages
Concepts Used
- Control structures and functions
- Arrays and character strings
- Pointers
- Structures
- Binary file handling (ifstream, ofstream)
 Requirements
- Windows (the program uses system("cls") to clear the screen)
- A C++ compiler, such as the MinGW compiler that comes with Code::Blocks
How to Run
Code::Blocks
1. Open Smart Exam and management.cpp
2. Choose Build and run.
Command line
bash
g++ SmartExam.cpp -o SmartExam
SmartExam.exe
Default Administrator Login
Username= admin       Password =1234
First-Time Setup
1. Log in as administrator and add a course, a teacher and students.
2. Log in as the teacher, create an exam and add questions.
3. Log in as a student and take the exam.
4. View the result as the student or the teacher.
Data Files

The program creates these files in the folder it runs from:

students.dat, teachers.dat, courses.dat, exams.dat, questions.dat, results.dat

They contain passwords in plain text, so do not upload them to GitHub. Add this line to your .gitignore file:

.dat
Limitations
- Passwords are not encrypted, and the administrator can see a student's password when searching.
- The administrator login is fixed in the code.
- Every student can see every exam.
- Exams have no time limit.

Author

Group 3 Students
