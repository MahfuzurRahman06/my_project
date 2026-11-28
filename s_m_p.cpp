
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <mysqlx/xdevapi.h>

using namespace std;

// Student Structure
struct Student
{
    int id;
    string name;
    int age;
    string department;
    double cgpa;
};

// Load Students from Database
vector<Student> getStudents(mysqlx::Session &connection)
{
    vector<Student> students;

    mysqlx::SqlResult result =
        connection.sql("SELECT * FROM students").execute();

    mysqlx::Row row;

    while ((row = result.fetchOne()))
    {
        Student s;

        s.id = row[0].get<int>();
        s.name = row[1].get<string>();
        s.age = row[2].get<int>();
        s.department = row[3].get<string>();
        s.cgpa = row[4].get<double>();

        students.push_back(s);
    }

    return students;
}

// Display Student
void displayStudent(Student s)
{
    cout << left
         << setw(10) << s.id
         << setw(20) << s.name
         << setw(10) << s.age
         << setw(20) << s.department
         << fixed << setprecision(2) << s.cgpa << endl;
}

// 1. Add Student
void addStudent(mysqlx::Session &connection)
{
    Student s;

    cout << "Enter ID: ";
    cin >> s.id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter CGPA: ";
    cin >> s.cgpa;

    connection.sql(
        "INSERT INTO students "
        "(id, name, age, department, cgpa) "
        "VALUES (?, ?, ?, ?, ?)"
    ).bind(
        s.id, s.name, s.age, s.department, s.cgpa
    ).execute();

    cout << "\nStudent Added Successfully!\n";
}

// 2. View All Students
void viewStudents(mysqlx::Session &connection)
{
    vector<Student> students = getStudents(connection);

    if (students.empty())
    {
        cout << "\nNo Student Found!\n";
        return;
    }

    cout << "\nID        Name                Age       Department          CGPA\n";
    cout << "------------------------------------------------------------------\n";

    for (Student s : students)
    {
        displayStudent(s);
    }
}

// 3. Search Student
void searchStudent(mysqlx::Session &connection)
{
    int id;

    cout << "Enter Student ID: ";
    cin >> id;

    mysqlx::SqlResult result =
        connection.sql("SELECT * FROM students WHERE id = ?")
        .bind(id).execute();

    mysqlx::Row row = result.fetchOne();

    if (row)
    {
        Student s;

        s.id = row[0].get<int>();
        s.name = row[1].get<string>();
        s.age = row[2].get<int>();
        s.department = row[3].get<string>();
        s.cgpa = row[4].get<double>();

        cout << "\nStudent Found!\n";
        displayStudent(s);
    }
    else
    {
        cout << "\nStudent Not Found!\n";
    }
}

// 4. Update Student
void updateStudent(mysqlx::Session &connection)
{
    int id;

    cout << "Enter Student ID to Update: ";
    cin >> id;

    mysqlx::SqlResult check =
        connection.sql("SELECT id FROM students WHERE id = ?")
        .bind(id).execute();

    mysqlx::Row row = check.fetchOne();

    if (!row)
    {
        cout << "\nStudent Not Found!\n";
        return;
    }

    Student s;
    s.id = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Name: ";
    getline(cin, s.name);

    cout << "Enter New Age: ";
    cin >> s.age;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Department: ";
    getline(cin, s.department);

    cout << "Enter New CGPA: ";
    cin >> s.cgpa;

    connection.sql(
        "UPDATE students SET name = ?, age = ?, "
        "department = ?, cgpa = ? WHERE id = ?"
    ).bind(
        s.name, s.age, s.department, s.cgpa, id
    ).execute();

    cout << "\nStudent Updated Successfully!\n";
}

// 5. Delete Student
void deleteStudent(mysqlx::Session &connection)
{
    int id;

    cout << "Enter Student ID to Delete: ";
    cin >> id;

    mysqlx::SqlResult result =
        connection.sql("DELETE FROM students WHERE id = ?")
        .bind(id).execute();

    if (result.getAffectedItemsCount() > 0)
    {
        cout << "\nStudent Deleted Successfully!\n";
    }
    else
    {
        cout << "\nStudent Not Found!\n";
    }
}

// 6. Sort by ID
void sortByID(mysqlx::Session &connection)
{
    vector<Student> students = getStudents(connection);

    sort(students.begin(), students.end(),
         [](Student a, Student b)
         {
             return a.id < b.id;
         });

    cout << "\nStudents Sorted by ID:\n";

    for (Student s : students)
    {
        displayStudent(s);
    }
}

// 7. Sort by CGPA
void sortByCGPA(mysqlx::Session &connection)
{
    vector<Student> students = getStudents(connection);

    sort(students.begin(), students.end(),
         [](Student a, Student b)
         {
             return a.cgpa > b.cgpa;
         });

    cout << "\nStudents Sorted by CGPA:\n";

    for (Student s : students)
    {
        displayStudent(s);
    }
}

// 8. Student Statistics
void studentStatistics(mysqlx::Session &connection)
{
    vector<Student> students = getStudents(connection);

    if (students.empty())
    {
        cout << "\nNo Student Data Available!\n";
        return;
    }

    double total = 0;
    double highest = students[0].cgpa;
    double lowest = students[0].cgpa;

    for (Student s : students)
    {
        total += s.cgpa;

        if (s.cgpa > highest)
        {
            highest = s.cgpa;
        }

        if (s.cgpa < lowest)
        {
            lowest = s.cgpa;
        }
    }

    double average = total / students.size();

    cout << "\n===== Student Statistics =====\n";
    cout << "Total Students: " << students.size() << endl;
    cout << "Average CGPA: " << average << endl;
    cout << "Highest CGPA: " << highest << endl;
    cout << "Lowest CGPA: " << lowest << endl;
}

// Main Function
int main()
{
    try
    {
        // Database Connection
        mysqlx::Session connection(
            "localhost",
            33060,
            "root",
            "USE_YOUR_PASSWORD_HERE"
        );

        cout << "Database Connected Successfully!\n";

        // Create and Select Database
        connection.sql(
            "CREATE DATABASE IF NOT EXISTS student_db"
        ).execute();

        connection.sql("USE student_db").execute();

        // Create Table
        connection.sql(
            "CREATE TABLE IF NOT EXISTS students ("
            "id INT PRIMARY KEY, "
            "name VARCHAR(100), "
            "age INT, "
            "department VARCHAR(50), "
            "cgpa DECIMAL(3,2))"
        ).execute();

        int choice;

        do
        {
            cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
            cout << "1. Add Student\n";
            cout << "2. View All Students\n";
            cout << "3. Search Student\n";
            cout << "4. Update Student\n";
            cout << "5. Delete Student\n";
            cout << "6. Sort by ID\n";
            cout << "7. Sort by CGPA\n";
            cout << "8. Student Statistics\n";
            cout << "0. Exit\n";

            cout << "\nEnter Your Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    addStudent(connection);
                    break;

                case 2:
                    viewStudents(connection);
                    break;

                case 3:
                    searchStudent(connection);
                    break;

                case 4:
                    updateStudent(connection);
                    break;

                case 5:
                    deleteStudent(connection);
                    break;

                case 6:
                    sortByID(connection);
                    break;

                case 7:
                    sortByCGPA(connection);
                    break;

                case 8:
                    studentStatistics(connection);
                    break;

                case 0:
                    cout << "\nProgram Exited Successfully!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Try Again.\n";
            }

        } while (choice != 0);
    }

    catch (const mysqlx::Error &error)
    {
        cout << "\nMySQL Error: " << error.what() << endl;
    }

    catch (const exception &error)
    {
        cout << "\nError: " << error.what() << endl;
    }

    return 0;

}
