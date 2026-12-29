// Yazar: Esra Doğan
// Tarih: 29.12.2026

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include <string>
#include "User.h"
using namespace std;

class Instructor : public User {
public:
    Instructor(int userID, string name, string username, string password, string title);

    string getTitle() const;
    string getRole() override;
    void showMenu(Department& dept) override;
    void printProperties() override;
    


private:
    string title;
};

#endif
