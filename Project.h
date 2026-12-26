// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#ifndef PROJECT_H
#define PROJECT_H
#include "Assessment.h"

class Project : public Assessment 
{
private:
    double bonusLimit;

public:
    Project(const std::string& name, double weight, double bonusLimit = 0.0); // Projeyi ad, agirlik ve ek puan limiti ile olusturur.
    double getMaxScore() const override; // Projenin bonus dahil alinabilecek en yuksek notunu dondurur.
    double contribution(double score) const override; // Proje notunun 100 uzerinden ortalamaya katkisini hesaplar.
};

#endif

