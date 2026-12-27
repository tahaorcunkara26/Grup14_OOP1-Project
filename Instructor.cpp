/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Instructor.h"
#include <iomanip>
#include "Department.h"
#include "Course.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"
#include "Utils.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Instructor::Instructor(int userID, const string& name, const string& username, const string& password, const string& title) // Ogretim elemani nesnesini akademik unvani ile olusturur.
    : User(userID, name, username, password), title(title) {}

string Instructor::getTitle() const { // Ogretim elemaninin akademik unvanini dondurur.
    return title;
}

string Instructor::getRole() const { // Kullanici rolu olarak "Instructor" dondurur.
    return "Instructor";
}

void Instructor::printProperties() const { // Ogretim elemaninin unvan, ad ve kimlik bilgilerini yazdirir.
    cout << "Instructor ID: " << getID() << " | Name: " << title << " " << getName() << "\n";
}

void Instructor::showMenu(Department& dept) { // Ogretim elemani menusunu gosterir ve ders islemlerini yurutur.
    Menu instMenu("Instructor Menu");
    instMenu.addOption("Show my courses");
    instMenu.addOption("Add assessment");
    instMenu.addOption("Change grading policy");
    instMenu.addOption("Start grading");
    instMenu.addOption("Enter score");
    instMenu.addOption("Finalize grades");
    instMenu.addOption("Show grade list");
    instMenu.addOption("Logout");

    while (true) {
        int choice = instMenu.getChoice();
        if (choice == -999 || choice == 8) {
            break;
        }

        try {
            if (choice == 1) {
                cout << "\n";
                printProperties();
                bool found = false;
                const vector<Course*>& allCourses = dept.getCourses();
                for (size_t i = 0; i < allCourses.size(); i++) {
                    if (allCourses[i]->getInstructor()->getID() == getID()) {
                        allCourses[i]->printProperties();
                        found = true;
                    }
                }
                if (!found) {
                    cout << "You have no assigned courses.\n";
                }
            } else if (choice >= 2 && choice <= 7) {
                // Ogretim elemani yalnizca kendi verdigi dersler uzerinde islem yapabilir
                cout << "\nCourse ID: ";
                int courseID = readInt();
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor()->getID() != getID()) {
                    throw runtime_error("You can only operate on your own courses.");
                }

                if (choice == 2) {
                    if (c->getStatus() != Open) {
                        throw runtime_error("Assessments can only be added while the course is Open.");
                    }
                    cout << "Assessment type (1. Exam, 2. Homework, 3. Project): ";
                    int type = readInt();
                    if (type < 1 || type > 3) {
                        throw invalid_argument("Invalid assessment type.");
                    }

                    cout << "Assessment name: ";
                    string aName;
                    getline(cin >> ws, aName);

                    cout << "Weight (%): ";
                    double weight = readDouble();

                    Assessment* newAssessment = nullptr;
                    if (type == 1) {
                        cout << "Minimum passing score (0 if none): ";
                        double minSc = readDouble();
                        newAssessment = new Exam(aName, weight, minSc);
                    } else if (type == 2) {
                        cout << "Maximum score: ";
                        double maxSc = readDouble();
                        newAssessment = new Homework(aName, weight, maxSc);
                    } else {
                        cout << "Bonus limit: ";
                        double bonus = readDouble();
                        newAssessment = new Project(aName, weight, bonus);
                    }

                    // Kural hatasi olursa olusturulan dinamik nesneyi temizleyip hatayi ilet
                    try {
                        c->addAssessment(newAssessment);
                    } catch (...) {
                        delete newAssessment;
                        throw;
                    }
                    cout << "Assessment added. Total weight: "
                         << fixed << setprecision(2) << c->getTotalWeight() << "%\n";

                } else if (choice == 3) {
                    if (c->getStatus() != Open) {
                        throw runtime_error("Grading policy can only be changed while the course is Open.");
                    }
                    cout << "Select policy (1. Letter Grading, 2. Pass/Fail Grading): ";
                    int pType = readInt();
                    GradingPolicy* newPolicy = nullptr;
                    if (pType == 1) {
                        newPolicy = new LetterGrading();
                    } else if (pType == 2) {
                        newPolicy = new PassFailGrading();
                    } else {
                        throw invalid_argument("Invalid grading policy option.");
                    }

                    try {
                        c->setPolicy(newPolicy);
                    } catch (...) {
                        delete newPolicy;
                        throw;
                    }
                    cout << "Grading policy updated successfully.\n";

                } else if (choice == 4) {
                    c->startGrading();
                    cout << "Grading started for " << c->getID() << " " << c->getName() << ".\n";

                } else if (choice == 5) {
                    if (c->getStatus() != Grading) {
                        throw runtime_error("Scores can only be entered while the course is in Grading status.");
                    }
                    const vector<Assessment*>& assessments = c->getAssessments();
                    cout << "Assessments:\n";
                    for (size_t i = 0; i < assessments.size(); i++) {
                        cout << "  " << (i + 1) << ". " << assessments[i]->getName()
                             << " (Weight: " << fixed << setprecision(2) << assessments[i]->getWeight()
                             << "%, Max Score: " << assessments[i]->getMaxScore() << ")\n";
                    }

                    cout << "Student ID: ";
                    int studentID = readInt();
                    cout << "Assessment number (1-" << assessments.size() << "): ";
                    int aNo = readInt();
                    cout << "Score: ";
                    double score = readDouble();

                    c->enterScore(studentID, aNo - 1, score);
                    cout << "Score saved successfully.\n";

                } else if (choice == 6) {
                    c->finalizeGrades();
                    cout << "Grades finalized for " << c->getID() << " " << c->getName() << ".\n";

                } else if (choice == 7) {
                    cout << "\n";
                    c->printGradeList();
                }
            } else {
                cout << "Invalid choice. Please try again.\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}


