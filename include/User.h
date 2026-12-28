// YUSUF BAYRAM
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class Department;

class User
{
    int userID;
    string name;
    string username;
    string password;

public:
    User(int userID, string name, string username, string password);
    int getID();
    string getName();
    bool checkAccount(string user, string pass);
    virtual string getRole() = 0;
    virtual void showMenu(Department &dept) = 0;
    virtual void printProperties() = 0;
    virtual ~User() = default;
};

#endif