// Yazar: Yasef Berkay Kocabey | Tarih: 2026-12-27
#include "LetterGrading.h"
#include <cmath>

std::string LetterGrading::letterFor(double average, bool passed) const {
    // Herhangi bir degerlendirme gecme kosulunu saglamadiysa not dogrudan FF olur
    if (!passed) {
        return "FF";
    }

    // Ortalama iki ondalik basamaga yuvarlanarak degerlendirilir
    double rounded = std::round(average * 100.0) / 100.0;

    if (rounded >= 90.0) return "AA";
    if (rounded >= 85.0) return "BA";
    if (rounded >= 80.0) return "BB";
    if (rounded >= 75.0) return "CB";
    if (rounded >= 70.0) return "CC";
    if (rounded >= 65.0) return "DC";
    if (rounded >= 60.0) return "DD";
    if (rounded >= 50.0) return "FD";
    return "FF";
}
