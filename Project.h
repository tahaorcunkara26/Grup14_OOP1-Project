/*
Hazirlayanlar:
   152120241079-Yasef Berkay Kocabey
Tarih: Aralik 2026
*/
#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"
#include <string>

// 100 uzerinden degerlendirilen ve ek bonus puani icerebilen proje sinifi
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
