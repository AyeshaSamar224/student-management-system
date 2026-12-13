// Student Management System - CS-111L, PF Lab
// Ayesha Samar 2630488 | Abdul Ahad 2630409 | Shahzaib Dilwar 2630379
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

const int MAX_STUDENTS = 100;
int regNo[MAX_STUDENTS], count = 0;
string studentName[MAX_STUDENTS], department[MAX_STUDENTS];
float marks[MAX_STUDENTS];
bool changed = false;

bool blank(string text);
bool validText(string text);
bool readNumber(string prompt, int& number, int low, int high);
bool readNumber(string prompt, float& number);
bool readText(string prompt, string& text);
float roundMarks(float value);
char grade(float value);
int findStudent(int registration);
void showStudent(int index);
void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void classSummary();
bool saveRecords();
bool loadRecords();

int main() {
    cout << "STUDENT MANAGEMENT SYSTEM - PF LAB\n";
    if (!loadRecords()) {
        cout << "Startup stopped. No data was saved.\n";
        return 1;
    }
    int choice = 6;
    do {
        cout << "\n1. Add Student\n2. View All Students\n3. Search Student\n"
             << "4. Update Student\n5. Delete Student\n6. Exit\n"
             << "7. Class Summary\n8. Save Records\n";
        if (!readNumber("Choice: ", choice, 1, 8)) break;
        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: break;
            case 7: classSummary(); break;
            case 8: saveRecords(); break;
        }
    } while (choice != 6 && cin);
    if (!cin) cout << "Input closed; unfinished entries were not stored.\n";
    if (changed && !saveRecords()) return 1;
    cout << "Goodbye.\n";
    return 0;
}

bool blank(string text) {
    for (int i = 0; i < int(text.length()); i++) {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r') return false;
    }
    return true;
}

bool validText(string text) {
    if (text.empty() || text.length() > 40 || blank(text)) return false;
    for (int i = 0; i < int(text.length()); i++) {
        if (text[i] < ' ' || text[i] > '~') return false;
    }
    return true;
}

// These overloads use reference parameters to return validated input.
bool readNumber(string prompt, int& number, int low, int high) {
    while (true) {
        cout << prompt;
        int value;
        cin >> value;
        bool valid = !cin.fail();
        if (!valid && cin.eof()) return false;
        cin.clear(); // Allow input again after letters were entered as a number.
        string rest;
        getline(cin, rest); // Remove the rest of this answer, including its newline.
        if (valid && blank(rest) && value >= low && value <= high) {
            number = value;
            return true;
        }
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
        if (cin.eof()) return false;
    }
}

bool readNumber(string prompt, float& number) {
    while (true) {
        cout << prompt;
        float value;
        cin >> value;
        bool valid = !cin.fail();
        if (!valid && cin.eof()) return false;
        cin.clear();
        string rest;
        getline(cin, rest);
        if (valid && blank(rest) && value >= 0 && value <= 100) {
            number = roundMarks(value);
            return true;
        }
        cout << "Enter numeric marks from 0 to 100.\n";
        if (cin.eof()) return false;
    }
}

bool readText(string prompt, string& text) {
    while (true) {
        cout << prompt;
        string answer;
        if (!getline(cin, answer)) return false;
        if (validText(answer)) {
            text = answer;
            return true;
        }
        cout << "Enter 1-40 printable characters; do not leave this field blank.\n";
    }
}

float roundMarks(float value) {
    return int(value * 100 + 0.5f) / 100.0f;
}

char grade(float value) {
    if (value >= 90) return 'A';
    else if (value >= 80) return 'B';
    else if (value >= 70) return 'C';
    else if (value >= 60) return 'D';
    else return 'F';
}

int findStudent(int registration) {
    for (int i = 0; i < count; i++) {
        if (regNo[i] == registration) return i;
    }
    return -1;
}

void showStudent(int index) {
    bool passed = marks[index] >= 60;
    cout << "\nRegistration: " << regNo[index] << "\nName: " << studentName[index]
         << "\nDepartment: " << department[index] << fixed << setprecision(2)
         << "\nMarks: " << marks[index] << "\nGrade: " << grade(marks[index])
         << " | Result: " << (passed ? "Pass" : "Fail") << "\n";
}

void addStudent() {
    if (count == MAX_STUDENTS) {
        cout << "The list is full (100 students).\n";
        return;
    }
    int registration;
    string name, course;
    float score;
    if (!readNumber("Registration (1-9999999): ", registration, 1, 9999999)) return;
    if (findStudent(registration) != -1) {
        cout << "Duplicate registration. No student was added.\n";
        return;
    }
    if (!readText("Name: ", name) || !readText("Department: ", course)) return;
    if (!readNumber("Marks (0-100): ", score)) return;
    // Commit only when all four temporary values are ready.
    regNo[count] = registration;
    studentName[count] = name;
    department[count] = course;
    marks[count] = score;
    count++;
    changed = true;
    cout << "Student added.\n";
    showStudent(count - 1);
}

void viewStudents() {
    if (count == 0) cout << "No student records.\n";
    cout << left << setw(10) << "Reg. No." << setw(42) << "Name"
         << setw(42) << "Department" << "Marks\n";
    for (int i = 0; i < count; i++) {
        cout << left << setw(10) << regNo[i] << setw(42) << studentName[i]
             << setw(42) << department[i] << fixed << setprecision(2) << marks[i] << "\n";
    }
    cout << "Records: " << count << "/100\n";
}

void searchStudent() {
    int registration;
    if (!readNumber("Registration to search: ", registration, 1, 9999999)) return;
    int index = findStudent(registration);
    if (index == -1) cout << "Student not found.\n";
    else showStudent(index);
}

void updateStudent() {
    int registration, field;
    if (!readNumber("Registration to update: ", registration, 1, 9999999)) return;
    int index = findStudent(registration);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    cout << "1. Name\n2. Department\n3. Marks\n0. Cancel\n";
    if (!readNumber("Field: ", field, 0, 3) || field == 0) return;
    string text;
    float score;
    if (field == 3) {
        if (!readNumber("New marks: ", score)) return;
        marks[index] = score;
    } else {
        if (!readText("New text: ", text)) return;
        if (field == 1) studentName[index] = text;
        else department[index] = text;
    }
    changed = true;
    cout << "Student updated.\n";
    showStudent(index);
}

void deleteStudent() {
    int registration, confirm;
    if (!readNumber("Registration to delete: ", registration, 1, 9999999)) return;
    int index = findStudent(registration);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    showStudent(index);
    if (!readNumber("Delete? 1=Yes, 0=No: ", confirm, 0, 1) || confirm == 0) return;
    for (int i = index; i < count - 1; i++) {
        regNo[i] = regNo[i + 1];
        studentName[i] = studentName[i + 1];
        department[i] = department[i + 1];
        marks[i] = marks[i + 1];
    }
    count--;
    changed = true;
    cout << "Student deleted.\n";
}

void classSummary() {
    if (count == 0) {
        cout << "No records; average, minimum and maximum are N/A.\n";
        return;
    }
    float total = 0, lowest = marks[0], highest = marks[0];
    int passed = 0;
    for (int i = 0; i < count; i++) {
        total += marks[i];
        if (marks[i] < lowest) lowest = marks[i];
        if (marks[i] > highest) highest = marks[i];
        if (marks[i] >= 60) passed++;
    }
    cout << "\nCLASS SUMMARY\nStudents: " << count << " | Passed: " << passed
         << " | Failed: " << count - passed << fixed << setprecision(2)
         << "\nTotal: " << total << "\nAverage: " << total / count
         << "\nMinimum: " << lowest << "\nMaximum: " << highest << "\n";
    char bands[5] = {'A', 'B', 'C', 'D', 'F'};
    for (int b = 0; b < 5; b++) {
        int frequency = 0;
        for (int i = 0; i < count; i++) {
            if (grade(marks[i]) == bands[b]) frequency++;
        }
        cout << "Grade " << bands[b] << ": " << frequency << "\n";
    }
    cout << "Lecture example: A90, B80, C70, D60, F below60; pass60.\n";
}

bool saveRecords() {
    ofstream file("students.txt"); // Simple direct saving, as in the lab examples.
    if (!file) {
        cout << "Save failed: cannot open students.txt.\n";
        return false;
    }
    file << count << "\n" << fixed << setprecision(2);
    for (int i = 0; i < count; i++) {
        file << regNo[i] << "\n" << studentName[i] << "\n"
             << department[i] << "\n" << marks[i] << "\n";
    }
    file.close();
    if (!file) {
        cout << "Save failed; students.txt may be incomplete. No automatic backup exists.\n";
        return false;
    }
    changed = false;
    cout << "Saved " << count << " records to students.txt.\n";
    return true;
}

bool loadRecords() {
    ifstream file("students.txt");
    if (!file) {
        cout << "students.txt cannot be opened. It may be missing or inaccessible.\n";
        cout << "Starting empty and saving later will replace any existing students.txt.\n";
        int start;
        return readNumber("Start empty? 1=Yes, 0=Stop: ", start, 0, 1) && start == 1;
    }
    int storedCount;
    string rest;
    if (!(file >> storedCount) || storedCount < 0 || storedCount > MAX_STUDENTS) return false;
    getline(file, rest);
    if (!blank(rest)) return false;
    for (int i = 0; i < storedCount; i++) {
        if (!(file >> regNo[i])) return false;
        getline(file, rest);
        if (!blank(rest)) return false;
        if (!getline(file, studentName[i]) || !getline(file, department[i])) return false;
        if (!studentName[i].empty() && studentName[i].back() == '\r') studentName[i].pop_back();
        if (!department[i].empty() && department[i].back() == '\r') department[i].pop_back();
        if (!(file >> marks[i])) return false;
        getline(file, rest);
        if (!blank(rest) || regNo[i] < 1 || regNo[i] > 9999999 ||
            !validText(studentName[i]) || !validText(department[i]) ||
            !(marks[i] >= 0 && marks[i] <= 100) || findStudent(regNo[i]) != -1) return false;
        marks[i] = roundMarks(marks[i]);
        count++;
    }
    while (getline(file, rest)) {
        if (!blank(rest)) return false;
    }
    if (file.bad()) return false;
    file.close();
    cout << "Loaded " << count << " records from students.txt.\n";
    return true;
}
