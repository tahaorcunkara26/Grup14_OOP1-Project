// Yazar: Yasef Berkay Kocabey | Tarih: 2026-12-27
#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif
