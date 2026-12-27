/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Enrollment.h"
#include <cmath>
#include "Student.h"
#include "Assessment.h"
#include <stdexcept>

using namespace std;

Enrollment::Enrollment(Student* student, size_t assessmentCount) // Ogrencinin derse kayit nesnesini baslangic notlari 0 olacak sekilde olusturur.
    : student(student), scores(assessmentCount, 0.0), average(0.0), letterGrade("-") {}

Student* Enrollment::getStudent() const { // Kayitli ogrencinin isaretcisini dondurur.
    return student;
}

const vector<double>& Enrollment::getScores() const { // Ogrencinin bu dersteki tum degerlendirme notlarini dondurur.
    return scores;
}

double Enrollment::getAverage() const { // Kesinlesen ders ortalamasini dondurur.
    return average;
}

string Enrollment::getLetterGrade() const { // Kesinlesen harf notunu dondurur.
    return letterGrade;
}

void Enrollment::addScoreSlot() { // Derse yeni degerlendirme eklendiginde not listesine 0 degeri ekler.
    scores.push_back(0.0);
}

void Enrollment::setScore(int index, double score) { // Belirtilen siradaki degerlendirme icin ogrencinin notunu kaydeder.
    if (index < 0 || index >= (int)scores.size()) {
        throw out_of_range("Invalid assessment index.");
    }
    scores[index] = score;
}

double Enrollment::calculateAverage(const vector<Assessment*>& assessments) { // Degerlendirme katkilarini toplayarak ders ortalamasini hesaplar.
    double sum = 0.0;
    for (size_t i = 0; i < assessments.size(); i++) {
        double sc = (i < scores.size()) ? scores[i] : 0.0;
        sum += assessments[i]->contribution(sc);
    }
    // Ortalama 100'u gecerse 100 alinir ve iki ondaliga yuvarlanir
    if (sum > 100.0) {
        sum = 100.0;
    }
    average = round(sum * 100.0) / 100.0;
    return average;
}

void Enrollment::setLetterGrade(const string& g) { // Hesaplanan harf notunu kayit nesnesine atar.
    letterGrade = g;
}



