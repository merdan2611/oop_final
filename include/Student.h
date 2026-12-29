// Yusuf Bayram 28.12.2026
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "User.h"
using namespace std;

class Department;

class Student : public User
{
    int maxCredits;

public:
    Student(int userID, string name, string username, string password, int maxCredits = 30);
    string getRole();
    int getMaxCredits();
    void showMenu(Department &dept);
    void printProperties();
    ~Student() = default;
};

#endif