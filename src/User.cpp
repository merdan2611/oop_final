// Yusuf Bayram 28.12.2026
#include "User.h"
using namespace std;

User::User(int userID, string name, string username, string password)
    : userID(userID), name(name), username(username), password(password) {}

int User::getID()
{
    return userID;
}

string User::getName()
{
    return name;
}

string User::getUsername()
{
    return username;
}

bool User::checkAccount(string user, string pass)
{
    return (username == user && password == pass);
}