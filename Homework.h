// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#ifndef HOMEWORK_H
#define HOMEWORK_H
#include "Assessment.h"

class Homework : public Assessment 
{
private:
    double maxScore;

public:
    Homework(const std::string& name, double weight, double maxScore); // Odevi ad, agirlik ve maksimum puan bilgisiyle olusturur.
    double getMaxScore() const override; // Odevin kendi maksimum puanini dondurur.
    double contribution(double score) const override; // Odev notunun maksimum puana oranla ortalamaya katkisini hesaplar.
};

#endif

