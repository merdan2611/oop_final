// 152120251073 YUSUF BAYRAM

#include "User.h"

using namespace std;

User::User()
{
    userID = 0;
    name = "";
    username = "";
    password = "";
}

int User::getID()
{
    return userID;
}

bool User::checkAccount(string user, string pass)
{
    return (username == user && password == pass);
}