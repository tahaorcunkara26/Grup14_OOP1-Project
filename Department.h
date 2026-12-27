/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

class User;
class Student;
class Course;

// Kullanicilari ve dersleri bir arada yoneten bolum sinifi
class Department
{
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

public:
    Department(const std::string& name); // Bolumu verilen isimle olusturur.
    ~Department(); // Bolume kayitli tum kullanici ve ders nesnelerini bellekten temizler.

    std::string getName() const; // Bolumun adini dondurur.
    const std::vector<Course*>& getCourses() const; // Bolumdeki tum derslerin listesini dondurur.

    void addUser(User* u); // Bolume yeni bir ogrenci veya ogretim elemani ekler.
    void addCourse(Course* c); // Bolume yeni bir ders ekler.
    void listAllCourses() const; // Bolumdeki tum derslerin ozelliklerini ekrana listeler.

    User* login(const std::string& user, const std::string& pass) const; // Kullanici adi ve sifre ile giris dogrulamasi yapar.
    Course* findCourse(int courseID) const; // Verilen ders kimligine sahip dersi bulup dondurur.
    void enroll(Student* s, int courseID); // Kredi sinirini kontrol ederek ogrenciyi istenen derse kaydeder.
    int totalCredits(int studentID) const; // Ogrencinin kayitli oldugu derslerin toplam kredisini hesaplar.
};

#endif
