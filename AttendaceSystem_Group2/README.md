# CMDP2063: Command-Line Attendance Tracking System

## 1. Project Overview
This project is a command-line attendance management system built for the School of Pre University and Continuing Education (SPACE). It simulates student attendance tracking entirely through terminal input without a graphical interface. The system loads and validates student and schedule data, automatically detects active classes based on system time, processes student check-ins with duplicate prevention, and generates detailed attendance reports.

## 2. Compilation Instructions
This project is built using strictly C89-compliant code and must be compiled using the provided Makefile.

**To compile the project:**
`make`
*(This uses the mandatory flags: `gcc -Wall -ansi -pedantic -Werror -g`)*

**To clean compiled binaries:**
`make clean`

**To compile and run the help menu (Sample Run):**
`make run`

## 3. Usage Examples
The system operates entirely via command-line arguments. Below are the supported commands:

* **Check in a student:**
    `./attendance --checkin 70001234`
* **View today's scheduled classes:**
    `./attendance --schedule`
* **View active or upcoming classes (within 1 hour):**
    `./attendance --active`
* **Generate an attendance report for a specific class:**
    `./attendance --report --class CMDP1023_LEC`
* **Generate a class report filtered by date:**
    `./attendance --report --class CMDP1023_LEC --date 2026-06-02`
* **View full attendance history for a specific student:**
    `./attendance --report --student 70001234`
* **Export a student's history to a CSV file:**
    `./attendance --report --student 70001234 --output report.csv`
* **Manually modify an attendance record:**
    `./attendance --modify --student 70001234 --class CMDP1023_LEC --status PRESENT`
* **Display the help menu:**
    `./attendance --help`

## 4. Data Files
The system relies on the following files located in the `data/` directory:

* `students.csv`: (Provided) Contains raw student records for loading and validation. Format: *Student ID, Name, Email, Course, Class Type*.
* `schedule.csv`: (Provided) Contains the class timetable for session matching. Format: *Class ID, Class Type, Day, Start Time, End Time*.
* `students.dat`: (Auto-generated) A persistent binary file created by the program after validating the `students.csv` file.
* `attendance.csv`: (Auto-generated) The master log file that stores all successful check-ins. Format: *Student ID, Class ID, Class Type, Date, Timestamp, Status*.

## 5. Team Contributions
| Dylan Chu Wei Hong | 700051813 | Modules Implemented | Notes |
| :--- | :--- | :--- | :--- |
| [Dylan Chu Wei Hong] | [700051813] | `main.c`, `students.c`, `Makefile` | Set up Git repository, led data validation, memory management, and project integration. |
| [Muammar Arief Haiqal bun Haizal] | [Their ID] | `schedule.c` | Implemented schedule loading, time parsing, and data validation logic. |
| [Cypherss Bantan anak Sigan] | [Their ID] | `attendance.c` | Implemented live system time matching, grace period logic, and duplicate prevention. |
| [Lee Ruo Yi] | [Their ID] | `reports.c` | Handled report generation, data filtering, and file exporting. |
| [Yuk Mei Mei] | [Their ID] | `reports.c`, QA Testing | Implemented administrative commands, ran Valgrind tests, and compiled `testing_evidence.pdf`. |
| [Radcliffe Oliver Bara anak Lawrence] | [Their ID] | Documentation & QA | Assisted with documentation, edge-case testing, and live demo preparation. *(Note: Adjust this table based on your actual 5 or 6 person split!)* |