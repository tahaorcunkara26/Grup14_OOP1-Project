/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Menu.h"
#include <iostream>
#include <sstream>

using namespace std;

Menu::Menu(const string& title) : title(title) {} // Menuyu verilen baslik ile olusturur.

void Menu::addOption(const string& option) // Menuye yeni bir secenek ekler.
{ 
    options.push_back(option);
}

int Menu::getChoice() const // Menuyu ekrana yazdirir ve kullanicinin secimini dondurur.
{ 
    cout << "\n" << title << "\n";
    for (size_t i = 0; i < options.size(); i++) 
    {
        cout << (i + 1) << ". " << options[i] << "\n";
    }
    cout << "Your choice: ";

    int choice;
    if (!(cin >> choice)) 
    {
        if (cin.eof()) 
        {
            return -999;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        return -1;
    }
    return choice;
}



