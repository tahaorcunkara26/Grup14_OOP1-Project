/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef USER_H
#define USER_H

#include <string>

class Department;

// Sisteme giris yapan tum kullanicilar icin soyut temel sinif (abstract base class)
class User
{
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    User(int userID, const std::string& name, const std::string& username, const std::string& password); // Kullanici bilgilerini baslatan kurucu fonksiyondur.
    virtual ~User(); // Bellek sizintisini onlemek icin tanimlanan sanal yikici fonksiyondur.

    int getID() const; // Kullanicinin benzersiz kimlik numarasini dondurur.
    std::string getName() const; // Kullanicinin adini ve soyadini dondurur.
    bool checkAccount(const std::string& user, const std::string& pass) const; // Giris yapilirken kullanici adi ve sifreyi kontrol eder.

    virtual std::string getRole() const = 0; // Kullanicinin rolunu metin olarak donduren saf sanal fonksiyondur.
    virtual void showMenu(Department& dept) = 0; // Kullanicinin rolune uygun menuyu gosteren saf sanal fonksiyondur.
    virtual void printProperties() const = 0; // Kullanicinin ozelliklerini ekrana yazdiran saf sanal fonksiyondur.
};

#endif
