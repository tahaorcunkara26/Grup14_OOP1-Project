// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#include "Exam.h"
#include <stdexcept>

Exam::Exam(const std::string& name, double weight, double minScore) // Sinavi ad, agirlik ve alt gecme notu ile olusturur.
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw std::invalid_argument("Minimum exam score must be between 0 and 100.");
    }
}

double Exam::getMaxScore() const { // Sinavin maksimum puani olan 100 degerini dondurur.
    return 100.0;
}

double Exam::contribution(double score) const { // Sinav notunun agirlikli ortalama katkisini hesaplar.
    return getWeight() * score / 100.0;
}

bool Exam::isPassing(double score) const { // Sinav notunun minScore degerine esit veya buyuk oldugunu kontrol eder.
    return score >= minScore;
}

