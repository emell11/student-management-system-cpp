#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

struct Student {
    int id;
    string firstName;
    string lastName;
    int age;
    string facultyNumber;
    double grade;
};

bool isOnlyLetters(const string& text) {
    if (text.empty()) {
        return false;
    }

    for (char c : text) {
        if (!isalpha(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

bool isOnlyDigits(const string& text) {
    if (text.empty()) {
        return false;
    }

    for (char c : text) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

bool idExists(const vector<Student>& students, int id) {
    for (const Student& student : students) {
        if (student.id == id) {
            return true;
        }
    }
    return false;
}

bool facultyExists(const vector<Student>& students, const string& facultyNumber) {
    for (const Student& student : students) {
        if (student.facultyNumber == facultyNumber) {
            return true;
        }
    }
    return false;
}

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    vector<Student> students;
    int choice;

    do {
        cout << "\n===== Student Management System =====" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. View Students" << endl;
        cout << "3. Search Student by ID" << endl;
        cout << "4. Delete Student" << endl;
        cout << "5. Exit" << endl;
        cout << "Choose an option: ";

        cin >> choice;

        if (cin.fail()) {
            clearInputStream();
            cout << "Invalid option. Please choose a number from 1 to 5." << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            Student s;
            string input;

            while (true) {
                cout << "Enter ID: ";
                cin >> input;

                if (!isOnlyDigits(input)) {
                    cout << "Invalid ID. ID must contain numbers only." << endl;
                    continue;
                }

                s.id = stoi(input);

                if (idExists(students, s.id)) {
                    cout << "ID already exists. Please enter a different ID." << endl;
                    continue;
                }

                break;
            }

            while (true) {
                cout << "Enter first name: ";
                cin >> s.firstName;

                if (!isOnlyLetters(s.firstName)) {
                    cout << "Invalid first name. First name must contain letters only." << endl;
                    continue;
                }

                break;
            }

            while (true) {
                cout << "Enter last name: ";
                cin >> s.lastName;

                if (!isOnlyLetters(s.lastName)) {
                    cout << "Invalid last name. Last name must contain letters only." << endl;
                    continue;
                }

                break;
            }

            while (true) {
                cout << "Enter age (10-99): ";
                cin >> input;

                if (!isOnlyDigits(input)) {
                    cout << "Invalid age. Age must contain numbers only." << endl;
                    continue;
                }

                if (input.length() != 2) {
                    cout << "Invalid age. Age must be exactly two digits." << endl;
                    continue;
                }

                s.age = stoi(input);

                if (s.age < 10 || s.age > 99) {
                    cout << "Invalid age. Age must be between 10 and 99." << endl;
                    continue;
                }

                break;
            }

            while (true) {
                cout << "Enter faculty number: ";
                cin >> s.facultyNumber;

                if (!isOnlyDigits(s.facultyNumber)) {
                    cout << "Invalid faculty number. Faculty number must contain numbers only." << endl;
                    continue;
                }

                if (s.facultyNumber == to_string(s.id)) {
                    cout << "Invalid faculty number. Faculty number cannot be the same as the ID." << endl;
                    continue;
                }

                if (facultyExists(students, s.facultyNumber)) {
                    cout << "Faculty number already exists. Please enter a different one." << endl;
                    continue;
                }

                break;
            }

            while (true) {
                cout << "Enter grade (2-6): ";
                cin >> s.grade;

                if (cin.fail()) {
                    clearInputStream();
                    cout << "Invalid grade. Grade must be a number between 2 and 6." << endl;
                    continue;
                }

                if (s.grade < 2 || s.grade > 6) {
                    cout << "Invalid grade. Grade must be between 2 and 6." << endl;
                    continue;
                }

                break;
            }

            students.push_back(s);
            cout << "Student added successfully." << endl;
            break;
        }

        case 2:
            if (students.empty()) {
                cout << "No students available." << endl;
            }
            else {
                for (int i = 0; i < students.size(); i++) {
                    cout << "\nStudent " << i + 1 << endl;
                    cout << "ID: " << students[i].id << endl;
                    cout << "First Name: " << students[i].firstName << endl;
                    cout << "Last Name: " << students[i].lastName << endl;
                    cout << "Age: " << students[i].age << endl;
                    cout << "Faculty Number: " << students[i].facultyNumber << endl;
                    cout << "Grade: " << students[i].grade << endl;
                }
            }
            break;

        case 3: {
            if (students.empty()) {
                cout << "No students available." << endl;
                break;
            }

            string input;
            int searchId;
            bool found = false;

            while (true) {
                cout << "Enter student ID: ";
                cin >> input;

                if (!isOnlyDigits(input)) {
                    cout << "Invalid ID. ID must contain numbers only." << endl;
                    continue;
                }

                searchId = stoi(input);
                break;
            }

            for (const Student& student : students) {
                if (student.id == searchId) {
                    cout << "\nStudent Found:" << endl;
                    cout << "ID: " << student.id << endl;
                    cout << "First Name: " << student.firstName << endl;
                    cout << "Last Name: " << student.lastName << endl;
                    cout << "Age: " << student.age << endl;
                    cout << "Faculty Number: " << student.facultyNumber << endl;
                    cout << "Grade: " << student.grade << endl;
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Student not found." << endl;
            }

            break;
        }

        case 4: {
            if (students.empty()) {
                cout << "No students available." << endl;
                break;
            }

            string input;
            int deleteId;
            bool found = false;

            while (true) {
                cout << "Enter student ID to delete: ";
                cin >> input;

                if (!isOnlyDigits(input)) {
                    cout << "Invalid ID. ID must contain numbers only." << endl;
                    continue;
                }

                deleteId = stoi(input);
                break;
            }

            for (int i = 0; i < students.size(); i++) {
                if (students[i].id == deleteId) {
                    students.erase(students.begin() + i);
                    cout << "Student deleted successfully." << endl;
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Student not found." << endl;
            }

            break;
        }

        case 5:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid option. Please choose a number from 1 to 5." << endl;
        }

    } while (choice != 5);

    return 0;
}