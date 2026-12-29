// Yusuf Bayram 28.12.2026
#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Department::Department(string name)
{
    this->name = name;
}

Department::~Department()
{
    for (size_t i = 0; i < users.size(); i++)
        delete users[i];
    for (size_t i = 0; i < courses.size(); i++)
        delete courses[i];
}

void Department::addUser(User *u)
{
    for (size_t i = 0; i < users.size(); i++)
    {
        if (users[i]->getID() == u->getID())
            throw runtime_error("Bu ID'ye sahip kullanici zaten var!");
    }
    users.push_back(u);
}

void Department::addCourse(Course *c)
{
    for (size_t i = 0; i < courses.size(); i++)
    {
        if (courses[i]->getID() == c->getID())
            throw runtime_error("Bu ID'ye sahip ders zaten var!");
    }
    courses.push_back(c);
}

User *Department::login(string user, string pass)
{
    for (size_t i = 0; i < users.size(); i++)
    {
        if (users[i]->checkAccount(user, pass))
            return users[i];
    }
    throw runtime_error("Kullanici bulunamadi veya sifre hatali!");
}

Course *Department::findCourse(int courseID)
{
    for (size_t i = 0; i < courses.size(); i++)
    {
        if (courses[i]->getID() == courseID)
            return courses[i];
    }
    throw runtime_error("Ders bulunamadi!");
}

const vector<Course *> &Department::getCourses()
{
    return courses;
}

void Department::enroll(Student *s, int courseID)
{
    Course *c = findCourse(courseID);
    int currentCredits = totalCredits(s->getID());
    if (currentCredits + c->getCredits() > s->getMaxCredits())
        throw runtime_error("Kredi siniri asildi!");
    c->enroll(s);
}

int Department::totalCredits(int studentID)
{
    int total = 0;
    for (size_t i = 0; i < courses.size(); i++)
    {
        if (courses[i]->hasStudent(studentID))
            total += courses[i]->getCredits();
    }
    return total;
}

void Department::listCourses()
{
    for (size_t i = 0; i < courses.size(); i++)
        courses[i]->printProperties();
}

void Department::printStudentCourses(int studentID)
{
    for (size_t i = 0; i < courses.size(); i++)
    {
        if (courses[i]->hasStudent(studentID))
        {
            courses[i]->printProperties();
            courses[i]->printStudentGrades(studentID);
        }
    }
}