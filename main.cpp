/*
Hazirlayanlar: Grup 14 
   152120241022-EfecanFil
   152120241021-TahaOrcunKara
   152120241079-Yasef Berkay Kocabey
 Dosya: main.cpp
Tarih:Aralik 2026
 Aciklama: Örnek verilerin oluşması ve ana menunun calistirilmasi
*/
#include <iostream>
#include <string>
#include <stdexcept>
#include "Department.h"
#include "Instructor.h"
#include "Student.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"


using namespace std;

void initializeData(Department& dept) { // Bolume baslangic icin ornek ogretim elemanlari, ogrenciler ve dersler ekler.
    // En az iki ogretim elemani olusturulur
    Instructor* inst1 = new Instructor(2001, "Serel Akyol", "sa", "12345", " Dr. Ogr Uyesi");
    Instructor* inst2 = new Instructor(2002, "Zeynep Celik", "zcelik", "12345", "Dr.Ogr Uyesi");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // En az bes ogrenci olusturulur
    Student* s1 = new Student(1001, "Taha Kara", "tk", "12345", 30);
    Student* s2 = new Student(1002, "Efecan Fil", "ef", "12345", 30);
    Student* s3 = new Student(1003, "Berkay Kocabey", "bk", "12345", 30);
    Student* s4 = new Student(1004, "Elif Arslan", "ea", "12345", 30);
    Student* s5 = new Student(1005, "Can Ozturk", "co", "12345", 6);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    // 1. Ders: Open durumunda, kayit ve daha sonra notlandirma testi icin hazir (4 kredi)
    Course* c1 = new Course(101, "Object Oriented Programming I", 4, 30, inst1, new LetterGrading());
    c1->addAssessment(new Exam("Midterm", 30, 0));
    c1->addAssessment(new Homework("Homework", 20, 10));
    c1->addAssessment(new Exam("Final", 50, 40));
    dept.addCourse(c1);
    dept.enroll(s2, 101);

    // 2. Ders: Finalized durumunda, kesinlesmis not listesi ornegi icin (4 kredi)
    Course* c2 = new Course(102, "Data Structures", 4, 20, inst1, new LetterGrading());
    c2->addAssessment(new Exam("Midterm", 30, 0));
    c2->addAssessment(new Project("Project", 30, 10));
    c2->addAssessment(new Exam("Final", 40, 40));
    dept.addCourse(c2);
    dept.enroll(s1, 102);
    dept.enroll(s2, 102);
    c2->startGrading();
    c2->enterScore(1001, 0, 75.0);
    c2->enterScore(1001, 1, 90.0);
    c2->enterScore(1001, 2, 80.0);
    c2->enterScore(1002, 0, 80.0);
    c2->enterScore(1002, 1, 105.0);
    c2->enterScore(1002, 2, 35.0);
    c2->finalizeGrades();

    // 3. Ders: Grading durumunda ve PassFailGrading politikasi kullaniyor (4 kredi)
    Course* c3 = new Course(103, "Engineering Ethics", 4, 25, inst2, new PassFailGrading());
    c3->addAssessment(new Exam("Quiz", 20, 0));
    c3->addAssessment(new Homework("Assignment", 30, 20));
    c3->addAssessment(new Project("Presentation", 50, 5));
    dept.addCourse(c3);
    dept.enroll(s1, 103);
    dept.enroll(s3, 103);
    dept.enroll(s5, 103);
    c3->startGrading();
    c3->enterScore(1001, 0, 80.0);
    c3->enterScore(1001, 1, 16.0);
    c3->enterScore(1001, 2, 85.0);
    c3->enterScore(1003, 0, 50.0);
    c3->enterScore(1003, 1, 10.0);
    c3->enterScore(1003, 2, 40.0);

    // 4. Ders: Open durumunda, kapasitesi dolu (2/2) ve toplam agirligi %80 (degerlendirme ekleme testi icin)
    Course* c4 = new Course(104, "Computer Networks", 3, 2, inst2, new LetterGrading());
    c4->addAssessment(new Exam("Midterm", 30, 0));
    c4->addAssessment(new Homework("Lab", 20, 10));
    c4->addAssessment(new Exam("Final", 30, 35));
    dept.addCourse(c4);
    dept.enroll(s3, 104);
    dept.enroll(s4, 104);
}

int main() { // Programi baslatir ve kullanici cikis yapana kadar ana menuyu calistirir.
    Department dept("Computer Engineering");
    initializeData(dept);

    Menu mainMenu("Main Menu");
    mainMenu.addOption("Login");
    mainMenu.addOption("List courses");
    mainMenu.addOption("Exit");

    while (true) {
        int choice = mainMenu.getChoice();
        if (choice == -999 || choice == 3) {
            cout << "Goodbye!\n";
            break;
        }

        if (choice == 1) {
            string username;
            string password;
            cout << "\nEnter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;

            try {
                User* currentUser = dept.login(username, password);
                cout << "Welcome, " << currentUser->getName()
                     << " (" << currentUser->getRole() << ")\n";
                currentUser->showMenu(dept);
            } catch (const exception& e) {
                cout << "Error: " << e.what() << "\n";
            }
        } else if (choice == 2) {
            dept.listAllCourses();
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}