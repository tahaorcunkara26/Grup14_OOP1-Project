// Yazar: Yasef Berkay Kocabey | Tarih: 2026-12-27
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <cassert>
#include <iostream>
#include <memory>

int main() {
    std::unique_ptr<GradingPolicy> letterPolicy = std::make_unique<LetterGrading>();
    std::unique_ptr<GradingPolicy> passFailPolicy = std::make_unique<PassFailGrading>();

    // PDF ornegi: 21 + 16 + 30 = 67.00 -> DC
    assert(letterPolicy->letterFor(67.0, true) == "DC");

    // Final baraji gecilmediginde ortalama yuksek olsa bile FF
    assert(letterPolicy->letterFor(85.0, false) == "FF");

    // Sinir degerler ve iki ondalik yuvarlama kontrolu
    assert(letterPolicy->letterFor(89.994, true) == "BB");
    assert(letterPolicy->letterFor(89.996, true) == "AA");
    assert(letterPolicy->letterFor(90.0, true) == "AA");
    assert(letterPolicy->letterFor(59.99, true) == "FD");
    assert(letterPolicy->letterFor(50.0, true) == "FD");
    assert(letterPolicy->letterFor(49.99, true) == "FF");

    // PassFailGrading testleri
    assert(passFailPolicy->letterFor(60.0, true) == "YT");
    assert(passFailPolicy->letterFor(59.99, true) == "YZ");
    assert(passFailPolicy->letterFor(95.0, false) == "YZ");

    // CourseStatus enum kontrolu
    CourseStatus status = CourseStatus::Open;
    assert(status == CourseStatus::Open);

    std::cout << "Tum GradingPolicy testleri basariyla gecti.\n";
    return 0;
}
