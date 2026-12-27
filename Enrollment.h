/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>
#include <cstddef>

class Student;
class Assessment;

// Bir ogrencinin bir derse olan kaydini ve notlarini tutan sinif
class Enrollment
{
private:
    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;

public:
    Enrollment(Student* student, size_t assessmentCount = 0); // Ogrencinin derse kayit nesnesini baslangic notlari 0 olacak sekilde olusturur.

    Student* getStudent() const; // Kayitli ogrencinin isaretcisini dondurur.
    const std::vector<double>& getScores() const; // Ogrencinin bu dersteki tum degerlendirme notlarini dondurur.
    double getAverage() const; // Kesinlesen ders ortalamasini dondurur.
    std::string getLetterGrade() const; // Kesinlesen harf notunu dondurur.

    void addScoreSlot(); // Derse yeni degerlendirme eklendiginde not listesine 0 degeri ekler.
    void setScore(int index, double score); // Belirtilen siradaki degerlendirme icin ogrencinin notunu kaydeder.
    double calculateAverage(const std::vector<Assessment*>& assessments); // Degerlendirme katkilarini toplayarak ders ortalamasini hesaplar.
    void setLetterGrade(const std::string& g); // Hesaplanan harf notunu kayit nesnesine atar.
};

#endif
