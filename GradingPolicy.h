// Yazar: Yasef Berkay Kocabey | Tarih: 2026-12-27
#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

enum class CourseStatus {
    Open,
    Grading,
    Finalized
};

// Not ortalamasi ve gecme durumuna gore harf/durum notu ureten soyut sinif
class GradingPolicy {
public:
    virtual ~GradingPolicy() = default;
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif
