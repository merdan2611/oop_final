//152120251122 Merdan Annageldiyev 28.12.2026

#include <string>
#include <iostream>
#include <iomanip>
#include "Course.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "Student.h"
#include <stdexcept>
using namespace std;

// Course kendi değerlendirmelerini ve kayıtlarını siler; öğrenci, öğretim elemanı ve politika ona ait değildir.
Course::~Course() {
    for (Assessment* a : assessments)
        delete a;
    for (Enrollment* e : enrollments)
        delete e;
}

int Course::getID() const {return this->courseID;}
int Course::getCredits() const {return this->credits;}
Instructor* Course::getInstructor() const {return this->instructor;}

bool Course::hasStudent(int studentID) const {
    for (const Enrollment* e : enrollments){
        if (e->getStudentId() == studentID)
            return true;
    }
    return false;
}

double Course::totalWeight() const {
    double total = 0;
    for (const Assessment* a : assessments)
        total += a->getWeight();
    return total;
}

// Toplam ağırlık 100'ü aşamaz (0.001 payı double yuvarlama hatası içindir).
void Course::addAssessment(Assessment* a) {
    if (a == nullptr)
        throw  invalid_argument("Assessment cannot be null.");
    if (status != CourseStatus::Open)                        
        throw  runtime_error("Assessments can only be added when the course is open.");
    if (totalWeight() + a->getWeight() > 100 + 0.001)        
        throw  runtime_error("Total weight cant pass 100.");

    assessments.push_back(a); 
}

void Course::setPolicy(GradingPolicy* p){
    if (p == nullptr)
        throw  invalid_argument("Grading policy cannot be null.");  
    if (status != CourseStatus::Open)                        
        throw  runtime_error("Grading policy can only be changed when the course is open.");
    this->policy = p;
}

// Kapasite dolmuşsa veya öğrenci zaten kayıtlıysa kaydı reddeder.
void Course::enroll(Student* s){
    if (s == nullptr)
        throw  invalid_argument("Student cannot be null.");
    if (status != CourseStatus::Open)                        
        throw  runtime_error("Students can only enroll when the course is open.");
    if (hasStudent(s->getID()))                              
        throw  runtime_error("Student is already enrolled in the course.");
    if ((int)enrollments.size() >= capacity)                 
        throw  runtime_error("Course capacity has been reached.");
    enrollments.push_back(new Enrollment(s));
}

void Course::drop(int studentID){
    if (status != CourseStatus::Open)                        
        throw  runtime_error("Students can only drop when the course is open.");
    for(size_t i = 0; i < enrollments.size(); ++i){
        if(enrollments[i]->getStudentId() == studentID){
            delete enrollments[i];
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw  runtime_error("Student not found in the course.");
}

// Open -> Grading. Toplam ağırlık tam 100 olmalı ve politika seçilmiş olmalı.
void Course::startGrading(){
    if (status != CourseStatus::Open)                        
        throw  runtime_error("Grading can only be started when the course is open.");
    if (totalWeight() < 100 - 0.001)                         
        throw  runtime_error("Total weight must be 100 to start grading.");
    if (policy == nullptr)
        throw  runtime_error("Course must have a grading policy to start grading.");
    for (Enrollment* e : enrollments)
        e->resetScores(assessments.size());
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score){
    if (status != CourseStatus::Grading)                    
        throw  runtime_error("Scores can only be entered when the course is in grading status.");
    if (index < 0 || index >= (int)assessments.size())
        throw  out_of_range("Assessment index is not valid.");
    for (Enrollment* e : enrollments){
        if (e->getStudentId() == studentID){
            assessments[index]->validateScore(score);
            e->setScore(index, score);
            return;
        }
    }
    throw  runtime_error("Student not found in the course.");
}

// Grading -> Finalized. Değerlendirmelerden biri bile geçilmediyse passed false olur.
void Course::finalizeGrades(){
    if (status != CourseStatus::Grading)                    
        throw  runtime_error("Grades can only be finalized when the course is in grading status.");
    for (Enrollment* e : enrollments){
        double average = e->calculateAverage(assessments);
        bool passed = true;
        for (size_t i = 0; i < assessments.size(); ++i){
            if (!assessments[i]->isPassing(e->getScores()[i]))
                passed = false;
        }
        e->setLetterGrade(policy->letterFor(average, passed));
    }
    status = CourseStatus::Finalized;
}

// Bütün öğrencilerin notlarını, ortalamalarını ve harf notlarını tablo olarak gösterir.
void Course::printGradeList(){
    if (status != CourseStatus::Finalized)                  
        throw  runtime_error("Grades can only be printed when the course is finalized.");
    cout << courseID << " " << name << " (Finalized)" << endl;
    cout << left << setw(8) << "No" << setw(20) << "Name" << " ";
    for (Assessment* a : assessments)
        cout << setw(10) << a->getName() << " ";
    cout << setw(10) << "Average" << "Letter" << endl;
    cout << fixed << setprecision(2);
    for (Enrollment* e : enrollments){
        cout << setw(8) << e->getStudentId() << setw(20) << e->getStudent()->getName() << " ";
        for (double score : e->getScores())
            cout << setw(10) << score << " ";
        cout << setw(10) << e->getAverage() << e->getLetterGrade() << endl;
    }
}

// Tek bir öğrencinin bu dersteki notlarını gösterir (öğrenci menüsü için).
void Course::printStudentGrades(int studentID){
    for (Enrollment* e : enrollments){
        if (e->getStudentId() == studentID){
            if (status == CourseStatus::Open){
                cout << "Scores: not entered yet" << endl;
                return;
            }
            cout << fixed << setprecision(2);
            for (size_t i = 0; i < assessments.size(); ++i)
                cout << assessments[i]->getName() << ": " << e->getScores()[i] << endl;
            if (status == CourseStatus::Finalized)
                cout << "Average: " << e->getAverage() << ", Letter: " << e->getLetterGrade() << endl;
            return;
        }
    }
    throw  runtime_error("Student not found in the course.");
}

void Course::printProperties(){
    cout << "Course ID: " << courseID << endl;
    cout << "Name: " << name << endl;
    cout << "Credits: " << credits << endl;
    cout << "Capacity: " << capacity << endl;
    cout << "Status: ";
    switch (status) {
        case CourseStatus::Open:
            cout << "Open";
            break;
        case CourseStatus::Grading:
            cout << "Grading";
            break;
        case CourseStatus::Finalized:
            cout << "Finalized";
            break;
    }
    cout << endl;
}

