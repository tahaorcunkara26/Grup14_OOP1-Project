/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
#include <string>

// Ders veren ve not giren ogretim elemani sinifi
class Instructor : public User
{
private:
    std::string title;

public:
    Instructor(int userID, const std::string& name, const std::string& username, const std::string& password, const std::string& title); // Ogretim elemani nesnesini akademik unvani ile olusturur.
    std::string getTitle() const; // Ogretim elemaninin akademik unvanini dondurur.

    std::string getRole() const override; // Kullanici rolu olarak "Instructor" dondurur.
    void showMenu(Department& dept) override; // Ogretim elemani menusunu gosterir ve ders islemlerini yurutur.
    void printProperties() const override; // Ogretim elemaninin unvan, ad ve kimlik bilgilerini yazdirir.
};

#endif
