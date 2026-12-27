/*
Grup: 14
Yazan: 152120241021 - Taha Orcun Kara
Tarih: Aralik 2026
*/
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Assessment.h"
#include "Menu.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

Student::Student(int userID, const string& name, const string& username, const string& password, int maxCredits) // Ogrenci nesnesini maksimum kredi siniri ile olusturur.
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) 
    {
        throw invalid_argument("Max credits must be greater than 0.");
    }
}

int Student::getMaxCredits() const { // Ogrencinin alabilecegi maksimum kredi sayisini dondurur.
    return maxCredits;
}

string Student::getRole() const { // Kullanici rolu olarak "Student" dondurur.
    return "Student";
}

void Student::printProperties() const // Ogrencinin kimlik, ad ve kredi siniri bilgilerini yazdirir.
{ 
    cout << "Student ID: " << getID() << " | Name: " << getName()
         << " | Max Credits: " << maxCredits << "\n";
}

void Student::showMenu(Department& dept)  // Ogrenci menusunu gosterir ve secilen islemleri calistirir.
{
    Menu studentMenu("Student Menu");
    studentMenu.addOption("List courses");
    studentMenu.addOption("Enroll in course");
    studentMenu.addOption("Drop course");
    studentMenu.addOption("Show my courses and grades");
    studentMenu.addOption("Logout");

    while (true) {
        int choice = studentMenu.getChoice();
        if (choice == -999 || choice == 5) {
            break;
        }

        try {
            if (choice == 1) {
                dept.listAllCourses();
            } else if (choice == 2) {
                cout << "\nCourse ID: ";
                int courseID = readInt();
                dept.enroll(this, courseID);
                Course* c = dept.findCourse(courseID);
                cout << "You enrolled in " << c->getID() << " " << c->getName()
                     << " (" << c->getCredits() << " credits).\n";
                cout << "Total credits: " << dept.totalCredits(getID()) << "/" << maxCredits << "\n";
            } else if (choice == 3) {
                cout << "\nCourse ID: ";
                int courseID = readInt();
                Course* c = dept.findCourse(courseID);
                c->drop(getID());
                cout << "You dropped " << c->getID() << " " << c->getName() << ".\n";
                cout << "Total credits: " << dept.totalCredits(getID()) << "/" << maxCredits << "\n";
            } else if (choice == 4) {
                cout << "\n";
                printProperties();
                cout << "Total credits: " << dept.totalCredits(getID()) << "/" << maxCredits << "\n";

                bool hasAnyCourse = false;
                const vector<Course*>& allCourses = dept.getCourses();
                for (size_t i = 0; i < allCourses.size(); i++) {
                    Course* c = allCourses[i];
                    const vector<Enrollment>& enrolls = c->getEnrollments();
                    for (size_t j = 0; j < enrolls.size(); j++) {
                        if (enrolls[j].getStudent()->getID() == getID()) {
                            hasAnyCourse = true;
                            cout << "\n" << c->getID() << " " << c->getName()
                                 << " (" << c->getCredits() << " credits) - Status: "
                                 << c->getStatusString() << "\n";

                            const vector<Assessment*>& assessments = c->getAssessments();
                            const vector<double>& scores = enrolls[j].getScores();
                            cout << "  Scores: ";
                            for (size_t k = 0; k < assessments.size(); k++) {
                                double sc = (k < scores.size()) ? scores[k] : 0.0;
                                cout << assessments[k]->getName() << ": "
                                     << fixed << setprecision(2) << sc;
                                if (k + 1 < assessments.size()) {
                                    cout << " | ";
                                }
                            }
                            cout << "\n";

                            if (c->getStatus() == Finalized) {
                                cout << "  Average: " << fixed << setprecision(2)
                                     << enrolls[j].getAverage()
                                     << " | Grade: " << enrolls[j].getLetterGrade() << "\n";
                            } else {
                                cout << "  Average: - | Grade: Not finalized\n";
                            }
                        }
                    }
                }

                if (!hasAnyCourse) {
                    cout << "You are not enrolled in any courses.\n";
                }
            } else {
                cout << "Invalid choice. Please try again.\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

