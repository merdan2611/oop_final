// 152120251073 YUSUF BAYRAM

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include <iostream>
using namespace std;

Department::Department(string name)
{
    this->name = name;
}

Department::~Department()
{
    for (int i = 0; i < users.size(); i++)
        delete users[i];

    for (int i = 0; i < courses.size(); i++)
        delete courses[i];
}

User *Department::login(string user, string pass)
{
    for (int i = 0; i < users.size(); i++)
    {
        if (users[i]->checkAccount(user, pass))
            return users[i];
    }
    cout << "Kullanici bulunamadi veya sifre hatali!\n";
    return nullptr;
}

Course *Department::findCourse(int courseID)
{
    for (int i = 0; i < courses.size(); i++)
    {
        if (courses[i]->getID() == courseID)
            return courses[i];
    }
    cout << "Ders bulunamadi!\n";
    return nullptr;
}

void Department::enroll(Student *s, int courseID)
{
    Course *c = findCourse(courseID);
    if (c == nullptr)
        return;

    int currentCredits = totalCredits(s->getID());
    if (currentCredits + c->getCredits() > s->getMaxCredits())
    {
        cout << "Hata: Kredi siniri asildi! Kayit yapilamadi. ("
             << currentCredits << "/" << s->getMaxCredits() << ")\n";
        return;
    }
    c->enroll(s);
}

int Department::totalCredits(int studentID)
{
    int total = 0;
    for (int i = 0; i < courses.size(); i++)
    {
        if (courses[i]->hasStudent(studentID))
        {
            total += courses[i]->getCredits();
        }
    }
    return total;
}

void Department::listCourses()
{
    for (int i = 0; i < courses.size(); i++)
    {
        courses[i]->printProperties();
    }
}

void Department::printStudentCourses(int studentID)
{
    for (int i = 0; i < courses.size(); i++)
    {
        if (courses[i]->hasStudent(studentID))
        {
            courses[i]->printProperties();
        }
    }
}
