// Yazar: Esra Dogan
// Tarih: 28.12.2026
#include "Menu.h"
#include <iostream>
#include <limits>
using namespace std;

Menu::Menu(const string& title) : title(title) {}

void Menu::addItem(const string& item){
    items.push_back(item);
}

void Menu::print() const{
    cout << "\n" << title << "\n";
    for (size_t i = 0; i < items.size(); i++)
        cout << i + 1 << ". " << items[i] << "\n";
}

// Geçerli bir seçim yapılana kadar sorar. Girdi biterse (EOF) çıkış seçeneğini döndürür.
int Menu::readChoice() const{
    int choice;
    while (true){
        cout << "Seciminiz: ";
        if (cin >> choice){
            if (choice >= 1 && choice <= (int)items.size())
                return choice;
        }else{
            if (cin.eof())
                return items.size();
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Gecersiz secim!\n";
    }
}
