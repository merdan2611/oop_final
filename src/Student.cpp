// 152120251073 YUSUF BAYRAM

#include "Student.h"
#include "Department.h"
#include "Course.h"
#include <iostream>

using namespace std;

Student::Student()
{
    maxCredits = 30;
}

string Student::getRole()
{
    return "Student";
}

void Student::showMenu(Department &dept)
{
    int choice = 0;
    while (choice != 5)
    {
        cout << "\n1. Dersleri listele\n";
        cout << "2. Derse kaydol\n";
        cout << "3. Dersi birak\n";
        cout << "4. Derslerimi ve notlarimi goster\n";
        cout << "5. Oturumu kapat\n";
        cout << "Secim: ";
        cin >> choice;

        if (choice == 1)
        {
            dept.listCourses();
        }
        else if (choice == 2)
        {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            dept.enroll(this, courseID);
        }
        else if (choice == 3)
        {
            int courseID;
            cout << "Ders kimligi: ";
            cin >> courseID;
            Course *c = dept.findCourse(courseID);
            if (c != nullptr)
                c->drop(getID());
        }
        else if (choice == 4)
        {
            dept.printStudentCourses(getID());
        }
    }
}

void Student::printProperties()
{
    cout << "ID: " << getID() << "\n";
    cout << "Rol: " << getRole() << "\n";
    cout << "Maksimum Kredi: " << maxCredits << "\n";
}

int Student::getMaxCredits()
{
    return maxCredits;
}

Student::~Student() {}