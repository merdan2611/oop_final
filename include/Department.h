// 152120251073 YUSUF BAYRAM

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
    User *login(string user, string pass);
    Course *findCourse(int courseID);
    void enroll(Student *s, int courseID);
    int totalCredits(int studentID);
    void listCourses();
    void printStudentCourses(int studentID);
    ~Department();
};

#endif