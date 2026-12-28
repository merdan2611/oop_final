// 152120251073 YUSUF BAYRAM

#ifndef USER_H
#define USER_H
#include <string>
#include "Department.h"
using namespace std;

class User
{
    int userID;
    string name;
    string username;
    string password;

public:
    User();
    int getID();
    bool checkAccount(string user, string pass);
    virtual string getRole() = 0;
    virtual void showMenu(Department &dept) = 0;
    virtual void printProperties() = 0;
    virtual ~User() = default;
};

#endif