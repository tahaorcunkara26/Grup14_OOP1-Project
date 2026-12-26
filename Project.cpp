// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#include "Project.h"
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit) // Projeyi ad, agirlik ve ek puan limiti ile olusturur.
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw std::invalid_argument("Project bonusLimit cannot be negative.");
    }
}

double Project::getMaxScore() const { // Projenin bonus dahil alinabilecek en yuksek notunu dondurur.
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const { // Proje notunun 100 uzerinden ortalamaya katkisini hesaplar.
    return getWeight() * score / 100.0;
}

