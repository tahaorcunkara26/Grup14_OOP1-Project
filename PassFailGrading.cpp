// Yazar: Yasef Berkay Kocabey | Tarih: 2026-12-27
#include "PassFailGrading.h"
#include <cmath>

std::string PassFailGrading::letterFor(double average, bool passed) const {
    // Gecme kosulu saglanmissa ve yuvarlanmis ortalama en az 60 ise YT
    double rounded = std::round(average * 100.0) / 100.0;
    if (passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}
