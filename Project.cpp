/*
Hazirlayanlar: Grup 14 
   152120241079-Yasef Berkay Kocabey
Tarih: Aralik 2026
*/
#include "Project.h"
#include <stdexcept>

using namespace std;

Project::Project(const string& name, double weight, double bonusLimit) // Projeyi ad, agirlik ve ek puan limiti ile olusturur.
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw invalid_argument("Project bonusLimit cannot be negative.");
    }
}

double Project::getMaxScore() const { // Projenin bonus dahil alinabilecek en yuksek notunu dondurur.
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const { // Proje notunun 100 uzerinden ortalamaya katkisini hesaplar.
    return getWeight() * score / 100.0;
}


