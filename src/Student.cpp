// Yusuf Bayram 28.12.2026
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace std;

Student::Student(int userID, string name, string username, string password, int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {}

string Student::getRole()
{
    return "Student";
}

int Student::getMaxCredits()
{
    return maxCredits;
}

void Student::printProperties()
{
    cout << "ID: " << getID() << "\n";
    cout << "Ad: " << getName() << "\n";
    cout << "Rol: " << getRole() << "\n";
    cout << "Maksimum Kredi: " << maxCredits << "\n";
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

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gecersiz secim!\n";
            continue;
        }

        try
        {
            if (choice == 1)
            {
                dept.listCourses();
            }
            else if (choice == 2)
            {
                int courseID;
                cout << "Ders kimligi: ";
                if (!(cin >> courseID))
                {
                    if (cin.eof())
                        break;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    throw runtime_error("Gecersiz ders kimligi!");
                }
                dept.enroll(this, courseID);
                cout << "Kayit basarili! Toplam kredi: "
                     << dept.totalCredits(getID()) << "/" << maxCredits << "\n";
            }
            else if (choice == 3)
            {
                int courseID;
                cout << "Ders kimligi: ";
                if (!(cin >> courseID))
                {
                    if (cin.eof())
                        break;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    throw runtime_error("Gecersiz ders kimligi!");
                }
                Course *c = dept.findCourse(courseID);
                c->drop(getID());
            }
            else if (choice == 4)
            {
                dept.printStudentCourses(getID());
            }
            else if (choice != 5)
            {
                cout << "Gecersiz secim!\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Hata: " << e.what() << "\n";
        }
    }
}