/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef COURSE_H
#define COURSE_H

#include "Enrollment.h"
#include <string>
#include <vector>

class Instructor;
class Student;
class Assessment;
class GradingPolicy;

// Dersin guncel durumunu belirten numaralandirma (enum) yapisi
enum CourseStatus
{
    Open,
    Grading,
    Finalized
};

// Donem icinde acilan bir dersi temsil eden sinif
class Course
{
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;

    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

public:
    Course(int courseID, const std::string& name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy); // Yeni bir dersi temel bilgileri ve not politikasi ile olusturur.
    ~Course(); // Derse ait dinamik degerlendirme ve politika nesnelerini bellekten siler.

    int getID() const; // Dersin kimlik numarasini dondurur.
    std::string getName() const; // Dersin adini dondurur.
    int getCredits() const; // Dersin kredi degerini dondurur.
    int getCapacity() const; // Dersin maksimum ogrenci kapasitesini dondurur.
    CourseStatus getStatus() const; // Dersin mevcut durumunu (Open, Grading, Finalized) dondurur.
    std::string getStatusString() const; // Dersin durumunu ekranda gostermek icin metin olarak dondurur.
    Instructor* getInstructor() const; // Dersi veren ogretim elemanini dondurur.
    const std::vector<Assessment*>& getAssessments() const; // Dersin degerlendirme listesini dondurur.
    const std::vector<Enrollment>& getEnrollments() const; // Derse kayitli ogrenci kayitlarini dondurur.
    double getTotalWeight() const; // Dersin mevcut degerlendirmelerinin toplam agirligini hesaplar.
    bool isEnrolled(int studentID) const; // Verilen ogrencinin bu derse kayitli olup olmadigini kontrol eder.

    void addAssessment(Assessment* a); // Derse yeni bir degerlendirme bileseni ekler.
    void setPolicy(GradingPolicy* p); // Dersin notlandirma politikasini degistirir.
    void enroll(Student* s); // Kapasite ve durum kontrolu yaparak ogrenciyi derse kaydeder.
    void drop(int studentID); // Ders acikken ogrencinin kaydini dersten siler.
    void startGrading(); // Toplam agirlik 100 ise dersi not girisi (Grading) durumuna gecirir.
    void enterScore(int studentID, int index, double score); // Ogrencinin belirtilen degerlendirmedeki notunu girer.
    void finalizeGrades(); // Tum ogrencilerin ortalama ve harf notlarini hesaplayip dersi kesinlestirir.
    void printGradeList() const; // Dersteki tum ogrencilerin not, ortalama ve harf listesini tablo halinde yazdirir.
    void printProperties() const; // Dersin temel bilgilerini ve doluluk durumunu ekrana yazdirir.
};

#endif
