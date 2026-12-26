/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "User.h"

using namespace std;

User::User(int userID, const string& name, const string& username, const string& password) // Kullanici bilgilerini baslatan kurucu fonksiyondur.
    : userID(userID), name(name), username(username), password(password) {}

User::~User() {} // Bellek sizintisini onlemek icin tanimlanan sanal yikici fonksiyondur.

int User::getID() const 
{ // Kullanicinin benzersiz kimlik numarasini dondurur.
    return userID;
}

string User::getName() const // Kullanicinin adini ve soyadini dondurur.
{ 
    return name;
}

bool User::checkAccount(const string& user, const string& pass) const // Giris yapilirken kullanici adi ve sifreyi kontrol eder.
{ 
    return (username == user && password == pass);
}



