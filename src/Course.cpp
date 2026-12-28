//152120251122 Merdan Annageldiyev 28.12.2026

#include <string>
#include "Course.h"
#include "Assessment.h"
#include <stdexcept>
using namespace std;

int Course::getId() const {return this->courseId;};
double Course::totalWeight() const {
    double total = 0;
    for (const Assessment* a : assessments)
        total += a->getWeight();
    return total;
}

void Course::addAssessment(Assessment* a) {
    if (a == nullptr)
        throw std::invalid_argument("Assessment cannot be null.");
    if (status != CourseStatus::Open)                        
        throw std::runtime_error("Grading can only be done when the course is open.");
    if (totalWeight() + a->getWeight() > 100 + 0.001)        
        throw std::runtime_error("Total weight cant pass 100.");

    assessments.push_back(a); 
}

void Course::setPolicy(GradingPolicy* p){
    if (p == nullptr)
        throw std::invalid_argument("Grading policy cannot be null.");  
    this->policy = p;
}

void Course::enroll(Student* s){
    if (s == nullptr)
        throw std::invalid_argument("Student cannot be null.");
    if (status != CourseStatus::Open)                        
        throw std::runtime_error("Grading can only be done when the course is open.");
    if (capacity <= 0)                                       
        throw std::runtime_error("Course capacity has been reached.");
    enrollments.push_back(s);
}

void Course::drop(studentID){
    if (status != CourseStatus::Open)                        
    throw std::runtime_error("Grading can only be done when the course is open.");
    for(int i = 0; i < enrollments.size(); ++i){
        if(enrollments[i]->getStudentId() == studentID){
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw std::runtime_error("Student not found in the course.");
}

void Course::startGrading(){
    if (status != CourseStatus::Open)                        
        throw std::runtime_error("Grading can only be done when the course is open.");
    status = CourseStatus::Grading;
}

void Course::enterScore(studentID, index, score){
    if (status != CourseStatus::Grading)                    
        throw std::runtime_error("Scores can only be entered when the course is in grading status.");
    for (Enrollment* e : enrollments){
        if (e->getStudentId() == studentID){
            e->enterScore(index, score);
            return;
        }
    }
    throw std::runtime_error("Student not found in the course.");
}

void Course::finalizeGrades(){
    if (status != CourseStatus::Grading)                    
        throw std::runtime_error("Grades can only be finalized when the course is in grading status.");
    for (Enrollment* e : enrollments){
        e->finalizeGrade(policy);
    }
    status = CourseStatus::Finalized;
}

void Course::printGradeList(){
    if (status != CourseStatus::Finalized)                  
        throw std::runtime_error("Grades can only be printed when the course is finalized.");
    for (Enrollment* e : enrollments){
        cout << "Student ID: " << e->getStudentId() << ", Final Grade: " << e->getFinalGrade() << endl;
    }
}

void Course::printProperties(){
    cout << "Course ID: " << courseId << endl;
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

