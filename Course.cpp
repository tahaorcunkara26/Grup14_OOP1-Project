/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Course.h"
#include "LetterGrading.h"
#include "Instructor.h"
#include "Student.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

using namespace std;

Course::Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy) // Yeni bir dersi temel bilgileri ve not politikasi ile olusturur.
    : courseID(courseID), name(name), credits(credits), capacity(capacity), status(Open), instructor(instructor), policy(policy) {
    if (credits <= 0 || capacity <= 0) 
    {
        delete policy;
        throw invalid_argument("Course credits and capacity must be positive.");
    }
    if (instructor == nullptr) 
    {
        delete policy;
        throw invalid_argument("Course must have an instructor.");
    }
    if (this->policy == nullptr) 
    {
        this->policy = new LetterGrading();
    }
}

Course::~Course() { // Derse ait dinamik degerlendirme ve politika nesnelerini bellekten siler.
    for (size_t i = 0; i < assessments.size(); i++) 
    {
        delete assessments[i];
    }
    delete policy;
}

int Course::getID() const 
{ // Dersin kimlik numarasini dondurur.
    return courseID;
}

string Course::getName() const 
{ // Dersin adini dondurur.
    return name;
}

int Course::getCredits() const 
{ // Dersin kredi degerini dondurur.
    return credits;
}

int Course::getCapacity() const 
{ // Dersin maksimum ogrenci kapasitesini dondurur.
    return capacity;
}

CourseStatus Course::getStatus() const 
{ // Dersin mevcut durumunu (Open, Grading, Finalized) dondurur.
    return status;
}

string Course::getStatusString() const
{ // Dersin durumunu ekranda gostermek icin metin olarak dondurur.
    if (status == Open) return "Open";
    if (status == Grading) return "Grading";
    return "Finalized";
}

Instructor* Course::getInstructor() const
{ // Dersi veren ogretim elemanini dondurur.
    return instructor;
}

const vector<Assessment*>& Course::getAssessments() const 
{ // Dersin degerlendirme listesini dondurur.
    return assessments;
}

const vector<Enrollment>& Course::getEnrollments() const 
{ // Derse kayitli ogrenci kayitlarini dondurur.
    return enrollments;
}

double Course::getTotalWeight() const 
{ // Dersin mevcut degerlendirmelerinin toplam agirligini hesaplar.
    double total = 0.0;
    for (size_t i = 0; i < assessments.size(); i++) {
        total += assessments[i]->getWeight();
    }
    return total;
}

bool Course::isEnrolled(int studentID) const 
{ // Verilen ogrencinin bu derse kayitli olup olmadigini kontrol eder.
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            return true;
        }
    }
    return false;
}

void Course::addAssessment(Assessment* a)
{ // Derse yeni bir degerlendirme bileseni ekler.
    if (a == nullptr) {
        throw invalid_argument("Assessment cannot be null.");
    }
    if (status != Open) {
        throw runtime_error("Assessments can only be added while the course is Open.");
    }
    if (getTotalWeight() + a->getWeight() > 100.0 + 1e-6) {
        throw runtime_error("Total assessment weight cannot exceed 100%.");
    }
    assessments.push_back(a);
    for (size_t i = 0; i < enrollments.size(); i++) {
        enrollments[i].addScoreSlot();
    }
}

void Course::setPolicy(GradingPolicy* p) 
{ // Dersin notlandirma politikasini degistirir.
    if (p == nullptr) {
        throw invalid_argument("Grading policy cannot be null.");
    }
    if (status != Open) {
        throw runtime_error("Grading policy can only be changed while the course is Open.");
    }
    if (policy != p) {
        delete policy;
        policy = p;
    }
}

void Course::enroll(Student* s)
{ // Kapasite ve durum kontrolu yaparak ogrenciyi derse kaydeder.
    if (s == nullptr) {
        throw invalid_argument("Student cannot be null.");
    }
    if (status != Open) {
        throw runtime_error("Enrollment is only allowed while the course is Open.");
    }
    if (isEnrolled(s->getID())) {
        throw runtime_error("Student is already enrolled in this course.");
    }
    if ((int)enrollments.size() >= capacity) {
        throw runtime_error("Course capacity is full.");
    }
    enrollments.push_back(Enrollment(s, assessments.size()));
}

void Course::drop(int studentID)
{ // Ders acikken ogrencinin kaydini dersten siler.
    if (status != Open) {
        throw runtime_error("Dropping a course is only allowed while the course is Open.");
    }
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw runtime_error("You are not enrolled in this course.");
}

void Course::startGrading()
{ // Toplam agirlik 100 ise dersi not girisi (Grading) durumuna gecirir.
    if (status != Open) {
        throw runtime_error("Grading can only be started from Open status.");
    }
    if (abs(getTotalWeight() - 100.0) > 1e-6) {
        throw runtime_error("Total assessment weight must be exactly 100% to start grading.");
    }
    status = Grading;
}

void Course::enterScore(int studentID, int index, double score)
{ // Ogrencinin belirtilen degerlendirmedeki notunu girer.
    if (status != Grading) {
        throw runtime_error("Scores can only be entered while the course is in Grading status.");
    }
    if (index < 0 || index >= (int)assessments.size()) 
    {
        throw out_of_range("Invalid assessment number.");
    }
    // Once notun gecerli aralikta olup olmadigi kontrol edilir
    assessments[index]->validateScore(score);

    for (size_t i = 0; i < enrollments.size(); i++) 
    {
        if (enrollments[i].getStudent()->getID() == studentID) 
        {
            enrollments[i].setScore(index, score);
            return;
        }
    }
    throw runtime_error("Student is not enrolled in this course.");
}

void Course::finalizeGrades() { // Tum ogrencilerin ortalama ve harf notlarini hesaplayip dersi kesinlestirir.
    if (status != Grading)
    {
        throw runtime_error("Grades can only be finalized from Grading status.");
    }
    for (size_t i = 0; i < enrollments.size(); i++)
    {
        double avg = enrollments[i].calculateAverage(assessments);
        bool passed = true;
        const vector<double>& sc = enrollments[i].getScores();
        for (size_t j = 0; j < assessments.size(); j++) {
            double scoreVal = (j < sc.size()) ? sc[j] : 0.0;
            if (!assessments[j]->isPassing(scoreVal)) {
                passed = false;
            }
        }
        enrollments[i].setLetterGrade(policy->letterFor(avg, passed));
    }
    status = Finalized;
}

void Course::printGradeList() const 
{ // Dersteki tum ogrencilerin not, ortalama ve harf listesini tablo halinde yazdirir.
    cout << courseID << " " << name << " (" << getStatusString() << ")\n";
    if (enrollments.empty()) {
        cout << "No students enrolled in this course.\n";
        return;
    }

    cout << left << setw(6) << "ID"
         << left << setw(18) << "Full Name";
    for (size_t i = 0; i < assessments.size(); i++) {
        int colW = (int)assessments[i]->getName().length() + 2;
        if (colW < 10) colW = 10;
        cout << right << setw(colW) << assessments[i]->getName();
    }
    cout << right << setw(10) << "Average"
         << "  " << left << "Grade\n";

    for (size_t i = 0; i < enrollments.size(); i++) {
        const Enrollment& e = enrollments[i];
        cout << left << setw(6) << e.getStudent()->getID()
             << left << setw(18) << e.getStudent()->getName();

        const vector<double>& sc = e.getScores();
        for (size_t j = 0; j < assessments.size(); j++) {
            int colW = (int)assessments[j]->getName().length() + 2;
            if (colW < 10) colW = 10;
            double val = (j < sc.size()) ? sc[j] : 0.0;
            cout << right << setw(colW)
                 << fixed << setprecision(2) << val;
        }

        if (status == Finalized) {
            cout << right << setw(10)
                 << fixed << setprecision(2) << e.getAverage()
                 << "  " << left << e.getLetterGrade() << "\n";
        } else {
            cout << right << setw(10) << "-"
                 << "  " << left << "-\n";
        }
    }
}

void Course::printProperties() const 
{ // Dersin temel bilgilerini ve doluluk durumunu ekrana yazdirir.
    cout << courseID << " - " << name
         << " | Credits: " << credits
         << " | Enrolled: " << enrollments.size() << "/" << capacity
         << " | Instructor: " << instructor->getTitle() << " " << instructor->getName()
         << " | Weight: " << defaultfloat << setprecision(4) << getTotalWeight() << "%"
         << " | Status: " << getStatusString() << "\n";
}



