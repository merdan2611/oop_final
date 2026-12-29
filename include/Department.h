// Yusuf Bayram 28.12.2026
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>
using namespace std;

class User;
class Course;
class Student;

class Department
{
    string name;
    vector<User *> users;
    vector<Course *> courses;

public:
    Department(string name);
    ~Department();
    void addUser(User *u);
    void addCourse(Course *c);
    User *login(string user, string pass);
    Course *findCourse(int courseID);
    const vector<Course *> &getCourses();
    void enroll(Student *s, int courseID);
    int totalCredits(int studentID);
    void listCourses();
    void printStudentCourses(int studentID);
};

#endif