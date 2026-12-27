// Efe Can Fil - 152120241022 | Grup 14 | 26.12.2026
#include "../Exam.h"
#include "../Homework.h"
#include "../Project.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

// Gecersiz puanda beklenen exception firlatilmali.
bool rejected(const Assessment& a, double score) {
    try { a.validateScore(score); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

int main() {
    Exam exam("Final", 50, 40);
    Homework hw("Homework", 20, 10);
    Project project("Project", 30, 10);
    const Assessment* items[] = {&exam, &hw, &project};
    double scores[] = {80, 8, 110};
    double expected[] = {40, 16, 33};
    double total = 0;
    // Ayni cagri her nesnenin kendi hesaplama metoduna gider.
    for (int i = 0; i < 3; ++i) {
        items[i]->validateScore(scores[i]);
        double points = items[i]->contribution(scores[i]);
        assert(points == expected[i]);
        total += points;
        std::cout << items[i]->getName() << ": " << points << '\n';
    }
    assert(total == 89);
    exam.validateScore(39);
    assert(!exam.isPassing(39) && exam.isPassing(40));
    assert(hw.isPassing(0) && project.isPassing(0));
    assert(rejected(hw, 11) && rejected(project, 111));
    assert(rejected(exam, -1) && rejected(exam, 101));
    std::cout << "Total: " << total << "\nFinal 39: fail, 40: pass\n";
}

