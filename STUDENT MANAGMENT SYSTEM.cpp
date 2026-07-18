#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

//=============================
// Student Class
//=============================
class Student
{
private:
    int id;
    string name;
    int age;
    string gender;
    string department;
    int year;
    string email;
    string phone;
    float marks;
    char grade;

public:
    Student()
    {
        id = 0;
        age = 0;
        year = 1;
        marks = 0;
        grade = 'F';
    }

    Student(int i, string n, int a, string g,
        string d, int y, string e,
        string p, float m)
    {
        id = i;
        name = n;
        age = a;
        gender = g;
        department = d;
        year = y;
        email = e;
        phone = p;
        marks = m;

        calculateGrade();
    }

    void calculateGrade()
    {
        if (marks >= 90)
            grade = 'A';
        else if (marks >= 80)
            grade = 'B';
        else if (marks >= 70)
            grade = 'C';
        else if (marks >= 60)
            grade = 'D';
        else
            grade = 'F';
    }

    // Getters
    int getID() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getDepartment() const { return department; }
    int getYear() const { return year; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    float getMarks() const { return marks; }
    char getGrade() const { return grade; }

    // Setters
    void setName(string n)
    {
        name = n;
    }

    void setAge(int a)
    {
        age = a;
    }

    void setGender(string g)
    {
        gender = g;
    }

    void setDepartment(string d)
    {
        department = d;
    }

    void setYear(int y)
    {
        year = y;
    }

    void setEmail(string e)
    {
        email = e;
    }

    void setPhone(string p)
    {
        phone = p;
    }

    void setMarks(float m)
    {
        marks = m;
        calculateGrade();
    }

    void display() const
    {
        cout << left
            << setw(8) << id
            << setw(20) << name
            << setw(6) << age
            << setw(10) << gender
            << setw(15) << department
            << setw(6) << year
            << setw(10) << marks
            << setw(8) << grade
            << endl;
    }

    void save(ofstream& file) const
    {
        file << id << endl;
        file << name << endl;
        file << age << endl;
        file << gender << endl;
        file << department << endl;
        file << year << endl;
        file << email << endl;
        file << phone << endl;
        file << marks << endl;
    }

    void load(ifstream& file)
    {
        file >> id;
        file.ignore();

        getline(file, name);

        file >> age;
        file.ignore();

        getline(file, gender);
        getline(file, department);

        file >> year;
        file.ignore();

        getline(file, email);
        getline(file, phone);

        file >> marks;
        file.ignore();

        calculateGrade();
    }
};

//=============================
// Global Variables
//=============================

vector<Student> students;

const string FILE_NAME = "students.txt";

//=============================
// Function Prototypes
//=============================

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

void sortByName();
void sortByMarks();

void showTopScorer();
void classStatistics();

void saveToFile();
void loadFromFile();

void clearDatabase();

int findStudent(int id);
bool idExists(int id);
int findStudent(int id)
{
    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].getID() == id)
            return i;
    }
    return -1;
}

//========================================
// Check if ID Exists
//========================================
bool idExists(int id)
{
    return findStudent(id) != -1;
}

//========================================
// Add Student
//========================================
void addStudent()
{
    int id, age, year;
    float marks;
    string name, gender, department, email, phone;

    cout << "\n===== Add Student =====\n";

    cout << "Enter ID: ";
    cin >> id;

    if (idExists(id))
    {
        cout << "Student ID already exists.\n";
        return;
    }

    cin.ignore();

    cout << "Name: ";
    getline(cin, name);

    cout << "Age: ";
    cin >> age;
    cin.ignore();

    cout << "Gender: ";
    getline(cin, gender);

    cout << "Department: ";
    getline(cin, department);

    cout << "Year: ";
    cin >> year;
    cin.ignore();

    cout << "Email: ";
    getline(cin, email);

    cout << "Phone: ";
    getline(cin, phone);

    cout << "Marks: ";
    cin >> marks;

    Student s(id, name, age, gender,
        department, year,
        email, phone, marks);

    students.push_back(s);

    cout << "\nStudent added successfully!\n";
}

//========================================
// Display Students
//========================================
void displayStudents()
{
    if (students.empty())
    {
        cout << "\nNo students found.\n";
        return;
    }

    cout << "\n";

    cout << left
        << setw(8) << "ID"
        << setw(20) << "Name"
        << setw(6) << "Age"
        << setw(10) << "Gender"
        << setw(15) << "Department"
        << setw(6) << "Year"
        << setw(10) << "Marks"
        << setw(8) << "Grade"
        << endl;

    cout << string(85, '-') << endl;

    for (const Student& s : students)
        s.display();
}

//========================================
// Search Student
//========================================
void searchStudent()
{
    int id;

    cout << "\nEnter Student ID: ";
    cin >> id;

    int index = findStudent(id);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    cout << "\nStudent Found\n\n";

    cout << left
        << setw(8) << "ID"
        << setw(20) << "Name"
        << setw(6) << "Age"
        << setw(10) << "Gender"
        << setw(15) << "Department"
        << setw(6) << "Year"
        << setw(10) << "Marks"
        << setw(8) << "Grade"
        << endl;

    students[index].display();
}
void updateStudent()
{
    int id;

    cout << "\nEnter Student ID to update: ";
    cin >> id;

    int index = findStudent(id);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    string name, gender, department, email, phone;
    int age, year;
    float marks;

    cin.ignore();

    cout << "\nNew Name: ";
    getline(cin, name);

    cout << "New Age: ";
    cin >> age;
    cin.ignore();

    cout << "New Gender: ";
    getline(cin, gender);

    cout << "New Department: ";
    getline(cin, department);

    cout << "New Year: ";
    cin >> year;
    cin.ignore();

    cout << "New Email: ";
    getline(cin, email);

    cout << "New Phone: ";
    getline(cin, phone);

    cout << "New Marks: ";
    cin >> marks;

    students[index].setName(name);
    students[index].setAge(age);
    students[index].setGender(gender);
    students[index].setDepartment(department);
    students[index].setYear(year);
    students[index].setEmail(email);
    students[index].setPhone(phone);
    students[index].setMarks(marks);

    cout << "\nStudent updated successfully!\n";
}

//========================================
// Delete Student
//========================================
void deleteStudent()
{
    int id;

    cout << "\nEnter Student ID to delete: ";
    cin >> id;

    int index = findStudent(id);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    students.erase(students.begin() + index);

    cout << "\nStudent deleted successfully!\n";
}
void saveToFile()
{
    ofstream file(FILE_NAME);

    if (!file)
    {
        cout << "Unable to open file.\n";
        return;
    }

    file << students.size() << endl;

    for (const Student& s : students)
    {
        s.save(file);
    }

    file.close();
}

//========================================
// Load Students from File
//========================================
void loadFromFile()
{
    ifstream file(FILE_NAME);

    if (!file)
        return;

    int count;
    file >> count;
    file.ignore();

    students.clear();

    for (int i = 0; i < count; i++)
    {
        Student s;
        s.load(file);
        students.push_back(s);
    }

    file.close();
}
void sortByName()
{
    sort(students.begin(), students.end(),
        [](const Student& a, const Student& b)
        {
            return a.getName() < b.getName();
        });

    cout << "\nSorted by name successfully!\n";
}

//========================================
// Sort by Marks
//========================================
void sortByMarks()
{
    sort(students.begin(), students.end(),
        [](const Student& a, const Student& b)
        {
            return a.getMarks() > b.getMarks();
        });

    cout << "\nSorted by marks successfully!\n";
}
void showTopScorer()
{
    if (students.empty())
    {
        cout << "\nNo students available.\n";
        return;
    }

    auto top = max_element(students.begin(), students.end(),
        [](const Student& a, const Student& b)
        {
            return a.getMarks() < b.getMarks();
        });

    cout << "\nTop Scorer\n";
    top->display();
}

//========================================
// Class Statistics
//========================================
void classStatistics()
{
    if (students.empty())
    {
        cout << "\nNo students available.\n";
        return;
    }

    float total = 0;
    float highest = students[0].getMarks();
    float lowest = students[0].getMarks();

    for (const Student& s : students)
    {
        total += s.getMarks();

        if (s.getMarks() > highest)
            highest = s.getMarks();

        if (s.getMarks() < lowest)
            lowest = s.getMarks();
    }

    cout << "\n===== Statistics =====\n";
    cout << "Students : " << students.size() << endl;
    cout << "Average  : " << total / students.size() << endl;
    cout << "Highest  : " << highest << endl;
    cout << "Lowest   : " << lowest << endl;
}
int main()
{
    loadFromFile();

    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "     STUDENT MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Sort by Name\n";
        cout << "7. Sort by Marks\n";
        cout << "8. Top Scorer\n";
        cout << "9. Class Statistics\n";
        cout << "10. Save Data\n";
        cout << "11. Exit\n";
        cout << "=====================================\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice)
        {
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
            sortByName();
            break;

        case 7:
            sortByMarks();
            break;

        case 8:
            showTopScorer();
            break;

        case 9:
            classStatistics();
            break;

        case 10:
            saveToFile();
            cout << "\nData saved successfully!\n";
            break;

        case 11:
            saveToFile();
            cout << "\nThank you for using Student Management System!\n";
            break;

        default:
            cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 11);

    return 0;
}