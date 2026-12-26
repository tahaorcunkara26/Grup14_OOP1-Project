/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include "Utils.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Department::Department(const string& name) : name(name) {} // Bolumu verilen isimle olusturur.

Department::~Department() { // Bolume kayitli tum kullanici ve ders nesnelerini bellekten temizler.
    for (size_t i = 0; i < courses.size(); i++) {
        delete courses[i];
    }
    for (size_t i = 0; i < users.size(); i++) {
        delete users[i];
    }
}

string Department::getName() const { // Bolumun adini dondurur.
    return name;
}

const vector<Course*>& Department::getCourses() const { // Bolumdeki tum derslerin listesini dondurur.
    return courses;
}

void Department::addUser(User* u) { // Bolume yeni bir ogrenci veya ogretim elemani ekler.
    if (u == nullptr) {
        throw invalid_argument("User cannot be null.");
    }
    if (findByID(users, u->getID()) != nullptr) {
        throw runtime_error("A user with this ID already exists.");
    }
    users.push_back(u);
}

void Department::addCourse(Course* c) { // Bolume yeni bir ders ekler.
    if (c == nullptr) {
        throw invalid_argument("Course cannot be null.");
    }
    if (findByID(courses, c->getID()) != nullptr) {
        throw runtime_error("A course with this ID already exists.");
    }
    courses.push_back(c);
}

void Department::listAllCourses() const { // Bolumdeki tum derslerin ozelliklerini ekrana listeler.
    cout << "\nCourses in " << name << ":\n";
    for (size_t i = 0; i < courses.size(); i++) {
        courses[i]->printProperties();
    }
}

User* Department::login(const string& user, const string& pass) const { // Kullanici adi ve sifre ile giris dogrulamasi yapar.
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }
    throw runtime_error("Invalid username or password.");
}

Course* Department::findCourse(int courseID) const { // Verilen ders kimligine sahip dersi bulup dondurur.
    Course* found = findByID(courses, courseID);
    if (found == nullptr) {
        throw runtime_error("Course not found.");
    }
    return found;
}

void Department::enroll(Student* s, int courseID) { // Kredi sinirini kontrol ederek ogrenciyi istenen derse kaydeder.
    if (s == nullptr) {
        throw invalid_argument("Student cannot be null.");
    }
    Course* c = findCourse(courseID);
    // Kredi kontrolunden once dersin durumu ve mukerrer kayit kontrolu yapilir
    if (c->getStatus() != Open) {
        throw runtime_error("Enrollment is only allowed while the course is Open.");
    }
    if (c->isEnrolled(s->getID())) {
        throw runtime_error("Student is already enrolled in this course.");
    }
    if (totalCredits(s->getID()) + c->getCredits() > s->getMaxCredits()) {
        throw runtime_error("Maximum credit limit exceeded.");
    }
    c->enroll(s);
}

int Department::totalCredits(int studentID) const { // Ogrencinin kayitli oldugu derslerin toplam kredisini hesaplar.
    int total = 0;
    for (size_t i = 0; i < courses.size(); i++) {
        if (courses[i]->isEnrolled(studentID)) {
            total += courses[i]->getCredits();
        }
    }
    return total;
}