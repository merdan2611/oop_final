//152120251122 Merdan Annageldiyev 28.12.2026

#ifndef COURSE_H
#define COURSE_H
#include "Assessment.h"
#include "Enrollment.h"

#include <string>
using namespace std;

enum class CourseStatus {Open, Grading, Finalized};

class Course: public Assessment{
    private: 
        double totalWeight() const;
        const int courseId;
        string name;
        int credits;
        int capacity;
        CourseStatus status;
        Instructor* instructor;
        vector<Assessment*> assessments;
        vector<Enrollment*> enrollments;
        GradingPolicy* policy;
    public:
        int getId() const;
        void addAssessment(Assessment* a);
        void setPolicy (GradingPolicy* p);
        void enroll(Student* s);
        void drop(studentID);
        void startGrading();
        void enterScore(studentID, index, score);
        void finalizeGrades();
        void printGradeList();
        void printProperties();
        
};

#endif