// Yazar: Esra Dogan
// Tarih: 28.12.2026
#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>
using namespace std;

// Numaralı bir konsol menüsü. Son seçenek her zaman çıkış seçeneğidir.
class Menu{
    private:
        string title;
        vector<string> items;
    public:
        Menu(const string& title);
        void addItem(const string& item);
        void print() const;
        int readChoice() const;
};

#endif
