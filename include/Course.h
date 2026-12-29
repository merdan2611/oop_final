//152120251122 Merdan Annageldiyev 28.12.2026

#ifndef COURSE_H
#define COURSE_H
#include "Assessment.h"
#include "Enrollment.h"

#include <string>
#include <vector>
using namespace std;

class Student;
class Instructor;
class GradingPolicy;

enum class CourseStatus {Open, Grading, Finalized};

// Dönem içinde açılan bir ders. Kapasite, ağırlık ve durum kurallarını bu class korur.
class Course{
    private: 
        double totalWeight() const;
        const int courseID;
        string name;
        int credits;
        int capacity;
        CourseStatus status;
        Instructor* instructor;
        vector<Assessment*> assessments;
        vector<Enrollment*> enrollments;
        GradingPolicy* policy; // birden çok ders aynı politikayı kullanabilir, Course silmez
    public:
        Course(int courseID, const string& name, int credits, int capacity, Instructor* instructor)
            : courseID(courseID), name(name), credits(credits), capacity(capacity), status(CourseStatus::Open), instructor(instructor), policy(nullptr) {}
        ~Course();
        Course(const Course&) = delete; // kopyası aynı pointer'ları iki kez silerdi
        int getID() const;
        int getCredits() const;
        Instructor* getInstructor() const;
        bool hasStudent(int studentID) const;
        void addAssessment(Assessment* a);
        void setPolicy (GradingPolicy* p);
        void enroll(Student* s);
        void drop(int studentID);
        void startGrading();
        void enterScore(int studentID, int index, double score);
        void finalizeGrades();
        void printGradeList();
        void printStudentGrades(int studentID);
        void printProperties();
        
};

#endif
