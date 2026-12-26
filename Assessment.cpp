// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#include "Assessment.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>

Assessment::Assessment(const std::string& name, double weight) // Degerlendirmeyi adi ve yuzde agirligi ile olusturur.
    : name(name), weight(weight) {
    if (weight <= 0.0 || weight > 100.0) {
        throw std::invalid_argument("Assessment weight must be between 0 and 100.");
    }
}

Assessment::~Assessment() {} // Soyut sinif icin sanal yikici fonksiyondur.

std::string Assessment::getName() const { // Degerlendirmenin adini dondurur.
    return name;
}

double Assessment::getWeight() const { // Degerlendirmenin ortalamadaki agirligini dondurur.
    return weight;
}

void Assessment::validateScore(double score) const { // Girilen notun gecerli aralikta olup olmadigini denetler.
    if (score < 0.0 || score > getMaxScore()) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << getMaxScore();
        throw std::invalid_argument("Score must be between 0.00 and " + oss.str() + ".");
    }
}

bool Assessment::isPassing(double score) const { // Notun alt sinir kosulunu saglayip saglamadigini kontrol eder.
    (void)score;
    return true;
}

