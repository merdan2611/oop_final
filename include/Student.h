// 152120251073 YUSUF BAYRAM

#ifndef STUDENT_H
#define STUDENT_H
#include <string>
#include "User.h"
#include "Department.h"
using namespace std;

class Student : public User
{
    int maxCredits;

public:
    Student();
    string getRole();
    void showMenu(Department &dept);
    void printProperties();
    int getMaxCredits();
    ~Student();
};

#endif