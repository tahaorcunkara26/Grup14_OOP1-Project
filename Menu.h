/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

// Konsol menulerini nesne tabanli yonetmek icin kullanilan sinif
class Menu
{
private:
    std::string title;
    std::vector<std::string> options;

public:
    Menu(const std::string& title); // Menuyu verilen baslik ile olusturur.
    void addOption(const std::string& option); // Menuye yeni bir secenek ekler.
    int getChoice() const; // Menuyu ekrana yazdirir ve kullanicinin secimini dondurur.
};

#endif
