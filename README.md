# Student Management System — PF version

This C++ console project uses the topics covered in the supplied PF Lab lectures: variables, input/output, conditions, loops, functions, references, overloading, one-dimensional arrays and simple file handling.

## Group and course

- Ayesha Samar — 2630488
- Abdul Ahad — 2630409
- Shahzaib Dilwar — 2630379
- Air University, Kharian Campus
- Programming Fundamentals Lab, CS-111L, Fall 2026
- Instructor: Mishal Fatima
- Submission deadline: 14 December 2026
- Degree/program: [Enter degree/program]
- Group number: [Enter group number]
- GitHub repository: [Insert actual accessible repository URL]

Fill the three bracketed fields before submission. No repository URL or historical division of work has been invented.

## Files

- `main.cpp`: the complete application; 333 readable lines, including comments and blank lines.
- `students.txt`: five fictional sample students in the simple format below.
- `README.txt`: a plain-text copy of these instructions.
- `VIVA_GUIDE.txt`: 20 questions based on this source.
- `DEMO_STEPS.txt`: a five-minute demonstration with checked results.
- `tests/`: actual text/JSON verification evidence and console captures.
- report/Assignment04_GroupXX_StudentManagementSystem.pdf: the matching 10-page report.
- report/Assignment04_GroupXX_StudentManagementSystem.docx: editable Word report.
- Student_Management_System_Presentation.pptx: ten editable slides with notes.
- LECTURE_TOPIC_MAP.txt: verified lecture pages for the concepts used.
- START_HERE.txt: quick start and remaining submission details.

The application is entirely C++. There is no Python source or Python runtime requirement in the submitted application.

## Compile and run

Extract the ZIP. Open `main.cpp` in Dev-C++, select C++11 if the compiler requires it, and use Compile & Run. Keep `students.txt` in the executable's working folder. The supplied file should produce the message `Loaded 5 records from students.txt.`

Command-line compilation:

```text
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp -o StudentManagementSystem.exe
```

Run `StudentManagementSystem.exe` in Windows Command Prompt or `./StudentManagementSystem.exe` in PowerShell. Rehearse on the actual Dev-C++ laptop before the presentation. Observed verification used g++ 14.2.0 on Linux; Dev-C++/Windows was not executed in that environment.

## Menu

| Choice | Operation |
|---|---|
| 1 | Add a student. |
| 2 | View all students. |
| 3 | Search by registration number. |
| 4 | Update one field: 1 Name, 2 Department, 3 Marks, 0 Cancel. |
| 5 | Delete after confirmation: 1 Yes, 0 No. |
| 6 | Exit and save complete changes. |
| 7 | Display the class summary. |
| 8 | Save immediately. |

Registration numbers cannot be changed through the update submenu. Names and departments can contain spaces. Duplicate registrations are rejected. Deleting a record frees one array slot; its registration may be entered again later.

## Simple array design

Four parallel arrays store the class: `regNo[]`, `studentName[]`, `department[]` and `marks[]`. The same index in all four arrays belongs to the same student. `count` records how many positions are occupied, from index 0 through count−1. The maximum is 100 students.

The arrays and count are global so the operation functions have short, easy-to-follow interfaces. Add assigns four values at one index. Search loops through registrations. Delete shifts all four arrays together and decreases count. There are no structures, classes, vectors or databases.

`readNumber` is meaningfully overloaded: the integer version handles menu choices and registrations; the float version handles marks. Both use reference parameters to return a valid answer. `grade(float)` receives a value and returns a character. Conditions, a switch, a do-while menu, while input loops, for traversals and a nested grade-count loop all perform actual tasks.

## Input and result rules

- Registrations: whole numbers from 1 to 9999999, unique in the current list.
- Names/departments: 1–40 printable ASCII characters, with at least one non-space character. Spaces are preserved. A pipe is allowed because this version's file format uses separate lines rather than pipe separators.
- Marks: numeric values from 0 to 100. Extra decimal places are rounded to two places before storage, display and grading; for example, 79.999 becomes 80.00. The program does not reject values merely for having more than two decimal places.
- Basic `cin` floating-point input also accepts a leading plus sign or scientific notation when its numeric value is in range. Letters, trailing numeric garbage and out-of-range values are rejected.
- The small input helpers use `cin.fail()`, `cin.clear()` and `getline` to recover from invalid input and remove the rest of the answer. They do not implement a custom number parser.

The lecture-aligned illustrative bands are A at 90 or above, B at 80, C at 70, D at 60, and F below 60. Passing starts at 60. These are the teaching example used in this project, **not a statement of Air University's official grading policy**. Grades and pass/fail results are calculated from marks; they are not separate saved fields.

The summary reports count, total, average, minimum, maximum, passed/failed counts and grade frequencies. With no records, average/minimum/maximum are N/A. Ordinary floats are used as taught; this is not a financial or exact-decimal calculation system.

## Sample records and checks

The fictional seed has registrations 101–105: Ali Khan 85.00, Sara Ahmed 91.00, Hassan Ali 67.50, Noor Fatima 48.00 and Bilal Ahmed 76.00. The expected total is 367.50, mean 73.50, minimum 48.00 and maximum 91.00. Four students pass, one fails, and every band A/B/C/D/F contains one student.

Adding 106, Zain Ahmed, Cyber Security, 88.50 gives grade B and six records. At that stage total marks are 456.00, average 76.00, passed 5 and failed 1. The separate demonstration guide makes further changes and lists the resulting figures.

## File format and saving

The first line is the student count. Each student then occupies four lines: registration, name, department and marks. The start of the supplied file is:

```text
5
101
Ali Khan
Computer Science
85.00
```

The next four lines describe registration 102, and so on. The file has no version marker, separator parser or backup mechanism. This format is different from the earlier advanced project; use the file supplied with this PF version.

`loadRecords` uses `ifstream`, reads the count and records, and checks capacity, duplicates, text and marks. Malformed files stop startup before any save. If the file cannot be opened, the program explains that it may be missing or inaccessible and asks whether to start empty. Choose 0 to stop and check the folder/permissions; choose 1 only when an empty list is intended. Saving that new list replaces any existing file.

`saveRecords` uses a direct `ofstream` write to `students.txt`, following the lecture approach. There is no automatic backup, temporary-file replacement or transaction guarantee. A failed write can leave an incomplete file. Keep a manual copy of the sample data before practice. Saving failures are reported; if complete changes still cannot be saved on exit, the program returns a nonzero status. Unsaved in-memory changes do not survive after the process ends.

Temporary variables hold input during add and selected-field updates. If input closes midway, incomplete input is not committed. Earlier complete changes still receive the normal exit-save attempt.

## Verification and limitations

The focused development run passed 21 tests, and independent review passed 18 checks. They cover records, selected-field updates, aligned array deletion, duplicate/range checks, grade boundaries, rounding, empty lists, persistence, partial input, capacity, malformed files and a failed output-file opening. Compilation produced no warnings with the stated flags. Evidence is included; the external development scripts are not part of the submission.

This version handles one operator and one local file. It has a 100-record capacity, one mark per student, linear search, no login/database/network/attendance system, and no deletion history or automatic backup. Proposed improvements include name search, sorting and multiple subjects. They have not been implemented.

## Before submitting

Enter the real program, group number and GitHub URL. Upload the source, data and README to the group's authorized repository and confirm the instructor can open it. Check actual individual contributions, compile on the demonstration laptop, and place the required report, presentation and source/data files in `PF_GroupXX_StudentManagementSystem.zip` with the assigned group number.
