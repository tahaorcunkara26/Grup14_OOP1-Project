/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Dosya: TestBranch2.cpp
Tarih: Aralik 2026
Aciklama: Branch2 kapsamindaki User, Student, Instructor, Course, Enrollment, Department, Menu ve Utils siniflarinin test programi
*/
#include <iostream>
#include <string>
#include <stdexcept>
#include "Department.h"
#include "User.h"
#include "Instructor.h"
#include "Student.h"
#include "Course.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "Utils.h"

using namespace std;

int main() { // Branch2 siniflarinin temel islevlerini ve hata durumlarini sirasiyla test eder.
    cout << "=== Branch 2 Class Tests ===\n\n";

    Department dept("Computer Engineering");

    // 1. User, Instructor ve Student siniflarinin testi
    cout << "--- 1. User, Instructor & Student Tests ---\n";
    Instructor* inst1 = new Instructor(2001, "Serel Akyol", "sa", "12345", "Dr. Ogr. Uyesi");
    Student* s1 = new Student(1001, "Taha Kara", "tk", "12345", 30);
    Student* s2 = new Student(1004, "Elif Arslan", "ea", "12345", 30);
    Student* s3 = new Student(1005, "Can Ozturk", "co", "12345", 6); // Kredi siniri testi icin maxCredits = 6

    dept.addUser(inst1);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);

    inst1->printProperties();
    s1->printProperties();
    cout << "Roles: " << inst1->getRole() << " / " << s1->getRole() << "\n";
    cout << "Account check (valid): " << (s1->checkAccount("tk", "12345") ? "OK" : "Failed") << "\n";
    cout << "Account check (invalid): " << (!s1->checkAccount("tk", "00000") ? "Rejected (OK)" : "Failed") << "\n";

    // 2. Department ve Utils (findByID) siniflarinin testi
    cout << "\n--- 2. Department & Utils (Login, Find, Credit Limit) Tests ---\n";
    Course* c1 = new Course(101, "Object Oriented Programming I", 4, 2, inst1, new LetterGrading()); // Kapasite = 2
    Course* c2 = new Course(102, "Data Structures", 4, 20, inst1, new LetterGrading());
    dept.addCourse(c1);
    dept.addCourse(c2);

    // Basarili ve hatali giris (login) testi
    User* loggedUser = dept.login("tk", "12345");
    cout << "Logged in: " << loggedUser->getName() << " (" << loggedUser->getRole() << ")\n";

    try {
        dept.login("tk", "wrongpass");
    } catch (const exception& e) {
        cout << "Expected login error: " << e.what() << "\n";
    }

    // Olmayan dersi arama testi (findByID sablonunu calistirir)
    try {
        dept.findCourse(999);
    } catch (const exception& e) {
        cout << "Expected findCourse error: " << e.what() << "\n";
    }

    // Kredi siniri (maxCredits = 6) kontrolu testi
    dept.enroll(s3, 101); // 4/6 kredi
    cout << "Can enrolled in 101. Total credits: " << dept.totalCredits(1005) << "/" << s3->getMaxCredits() << "\n";

    try {
        dept.enroll(s3, 102); // 4 + 4 = 8 > 6 (hata firlatmali)
    } catch (const exception& e) {
        cout << "Expected credit limit error: " << e.what() << "\n";
    }

    // 3. Course ve Enrollment siniflarinin testi
    cout << "\n--- 3. Course & Enrollment (Capacity, Drop, Grading Flow) Tests ---\n";
    dept.enroll(s1, 101); // 101 dersi kapasitesi doldu (2/2)

    // Ayni derse tekrar kayit denemesi
    try {
        dept.enroll(s1, 101);
    } catch (const exception& e) {
        cout << "Expected duplicate enroll error: " << e.what() << "\n";
    }

    // Kapasitesi dolu derse kayit denemesi
    try {
        dept.enroll(s2, 101);
    } catch (const exception& e) {
        cout << "Expected capacity error: " << e.what() << "\n";
    }

    // Dersi birakma (drop) ve acilan kontenjana kayit testi
    c1->drop(1005);
    dept.enroll(s2, 101);
    dept.listAllCourses();

    // Toplam agirlik %100 olmadan not girisini baslatma testi
    c1->addAssessment(new Exam("Midterm", 30, 0));
    c1->addAssessment(new Homework("Homework", 20, 10));

    try {
        c1->startGrading(); // Su an %50
    } catch (const exception& e) {
        cout << "Expected startGrading weight error: " << e.what() << "\n";
    }

    // Agirligi %100'e tamamlayip not girisi ve kesinlestirme (Enrollment hesaplamalarini test eder)
    c1->addAssessment(new Exam("Final", 50, 40));
    c1->startGrading();

    // Ders Grading durumundayken yeni kayit engeli testi
    try {
        dept.enroll(s3, 101);
    } catch (const exception& e) {
        cout << "Expected status error on enroll: " << e.what() << "\n";
    }

    c1->enterScore(1001, 0, 80.0);
    c1->enterScore(1001, 1, 9.0);
    c1->enterScore(1001, 2, 75.0);

    c1->enterScore(1004, 0, 70.0);
    c1->enterScore(1004, 1, 8.0);
    c1->enterScore(1004, 2, 60.0);

    c1->finalizeGrades();
    cout << "\nFinalized Grade List:\n";
    c1->printGradeList();

    // 4. Menu sinifi nesne testi
    Menu testMenu("Sample Menu");
    testMenu.addOption("Login");
    testMenu.addOption("Exit");

    cout << "\n=== All Branch 2 Tests Completed ===\n";
    return 0;
}
