
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// Student structure
struct Student {
    int id;
    string name;
    int age;
    string course;
    string phone;
};

vector<Student> students;
const string FILE_NAME = "students.txt";

// Read integer safely
int readInt(string message) {
    int value;
    string input;

    while (true) {
        cout << message;
        getline(cin, input);

        try {
            size_t pos;
            value = stoi(input, &pos);

            if (pos == input.size()) {
                return value;
            }
        }
        catch (...) {
            // Invalid input
        }

        cout << "Invalid input! Please enter a number.\n";
    }
}

// Read text safely
string readText(string message) {
    string value;

    while (true) {
        cout << message;
        getline(cin, value);

        if (!value.empty() && value.find('|') == string::npos) {
            return value;
        }

        cout << "Input cannot be empty or contain |.\n";
    }
}

// Find student by ID
int findStudent(int id) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Save records to file
void saveToFile() {
    ofstream file(FILE_NAME);

    if (!file) {
        cout << "Error: Unable to save student records!\n";
        return;
    }

    for (const Student &s : students) {
        file << s.id << "|"
             << s.name << "|"
             << s.age << "|"
             << s.course << "|"
             << s.phone << "\n";
    }

    file.close();
}

// Load records from file
void loadFromFile() {
    ifstream file(FILE_NAME);

    if (!file) {
        return;
    }

    students.clear();
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string id, age;

        if (getline(ss, id, '|') &&
            getline(ss, s.name, '|') &&
            getline(ss, age, '|') &&
            getline(ss, s.course, '|') &&
            getline(ss, s.phone)) {

            try {
                size_t p1, p2;
                s.id = stoi(id, &p1);
                s.age = stoi(age, &p2);

                if (p1 == id.size() && p2 == age.size()
                    && s.id > 0 && s.age > 0
                    && findStudent(s.id) == -1) {
                    students.push_back(s);
                }
            }
            catch (...) {
                // Skip invalid records
            }
        }
    }

    file.close();
}

// Add student
void addStudent() {
    cout << "\n===== ADD STUDENT =====\n";

    Student s;

    s.id = readInt("Enter Student ID: ");

    if (s.id <= 0) {
        cout << "ID must be positive!\n";
        return;
    }

    if (findStudent(s.id) != -1) {
        cout << "Student ID already exists!\n";
        return;
    }

    s.name = readText("Enter Student Name: ");

    s.age = readInt("Enter Student Age: ");

    if (s.age <= 0 || s.age > 120) {
        cout << "Invalid age!\n";
        return;
    }

    s.course = readText("Enter Course: ");
    s.phone = readText("Enter Phone Number: ");

    students.push_back(s);
    saveToFile();

    cout << "\nStudent added successfully!\n";
}

// Display all students
void displayStudents() {
    cout << "\n========== STUDENT RECORDS ==========\n";

    if (students.empty()) {
        cout << "No student records found!\n";
        return;
    }

    cout << "\nID\tName\t\tAge\tCourse\t\tPhone\n";
    cout << "----------------------------------------------------------\n";

    for (const Student &s : students) {
        cout << s.id << "\t"
             << s.name << "\t\t"
             << s.age << "\t"
             << s.course << "\t\t"
             << s.phone << "\n";
    }

    cout << "----------------------------------------------------------\n";
}

// Search student
void searchStudent() {
    cout << "\n===== SEARCH STUDENT =====\n";

    int id = readInt("Enter Student ID: ");
    int index = findStudent(id);

    if (index == -1) {
        cout << "Student not found!\n";
        return;
    }

    Student s = students[index];

    cout << "\nStudent Found!\n";
    cout << "ID     : " << s.id << "\n";
    cout << "Name   : " << s.name << "\n";
    cout << "Age    : " << s.age << "\n";
    cout << "Course : " << s.course << "\n";
    cout << "Phone  : " << s.phone << "\n";
}

// Update student
void updateStudent() {
    cout << "\n===== UPDATE STUDENT =====\n";

    int id = readInt("Enter Student ID: ");
    int index = findStudent(id);

    if (index == -1) {
        cout << "Student not found!\n";
        return;
    }

    cout << "\nEnter New Details:\n";

    students[index].name = readText("Enter New Name: ");

    int age = readInt("Enter New Age: ");

    if (age <= 0 || age > 120) {
        cout << "Invalid age! Update cancelled.\n";
        return;
    }

    students[index].age = age;
    students[index].course = readText("Enter New Course: ");
    students[index].phone = readText("Enter New Phone: ");

    saveToFile();

    cout << "\nStudent updated successfully!\n";
}

// Delete student
void deleteStudent() {
    cout << "\n===== DELETE STUDENT =====\n";

    int id = readInt("Enter Student ID: ");
    int index = findStudent(id);

    if (index == -1) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Student Name: " << students[index].name << "\n";

    string confirm;
    cout << "Are you sure you want to delete? (yes/no): ";
    getline(cin, confirm);

    if (confirm == "yes" || confirm == "YES" || confirm == "Yes") {
        students.erase(students.begin() + index);
        saveToFile();

        cout << "Student deleted successfully!\n";
    }
    else {
        cout << "Delete operation cancelled.\n";
    }
}

// Main function
int main() {

    loadFromFile();

    int choice;

    do {
        cout << "\n";
        cout << "=====================================\n";
        cout << "     STUDENT MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "=====================================\n";

        choice = readInt("Enter Your Choice: ");

        switch (choice) {

            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank you for using Student Management System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
