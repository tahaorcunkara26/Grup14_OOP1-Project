// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#ifndef EXAM_H
#define EXAM_H
#include "Assessment.h"

class Exam : public Assessment 
{
private:
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScore = 0.0); // Sinavi ad, agirlik ve alt gecme notu ile olusturur.
    double getMaxScore() const override; // Sinavin maksimum puani olan 100 degerini dondurur.
    double contribution(double score) const override; // Sinav notunun agirlikli ortalama katkisini hesaplar.
    bool isPassing(double score) const override; // Sinav notunun minScore degerine esit veya buyuk oldugunu kontrol eder.
};

#endif

