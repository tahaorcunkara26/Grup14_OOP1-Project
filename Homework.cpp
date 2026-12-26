// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#include "Homework.h"
#include <stdexcept>

Homework::Homework(const std::string& name, double weight, double maxScore) // Odevi ad, agirlik ve maksimum puan bilgisiyle olusturur.
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw std::invalid_argument("Homework maxScore must be greater than 0.");
    }
}

double Homework::getMaxScore() const { // Odevin kendi maksimum puanini dondurur.
    return maxScore;
}

double Homework::contribution(double score) const { // Odev notunun maksimum puana oranla ortalamaya katkisini hesaplar.
    return getWeight() * score / maxScore;
}

