/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include <string>

// Derslere kayit olan ogrenci sinifi
class Student : public User
{
private:
    int maxCredits;

public:
    Student(int userID, const std::string& name, const std::string& username, const std::string& password, int maxCredits = 30); // Ogrenci nesnesini maksimum kredi siniri ile olusturur.
    int getMaxCredits() const; // Ogrencinin alabilecegi maksimum kredi sayisini dondurur.

    std::string getRole() const override; // Kullanici rolu olarak "Student" dondurur.
    void showMenu(Department& dept) override; // Ogrenci menusunu gosterir ve secilen islemleri calistirir.
    void printProperties() const override; // Ogrencinin kimlik, ad ve kredi siniri bilgilerini yazdirir.
};

#endif
