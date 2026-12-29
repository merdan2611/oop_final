//152120251122 Merdan Annageldiyev 28.12.2026
#ifndef ENROLLMENT_H
#define ENROLLMENT_H
#include <string>
#include <vector>
#include "Assessment.h"
using namespace std;

class Student;

// Bir öğrencinin bir derse kaydı: notları, ortalaması ve harf notu.
class Enrollment{
    private:
        Student* student;
        vector<double> scores; // sırası dersin değerlendirmeleriyle aynıdır
        double average;
        string letterGrade;
    public:
        Enrollment(Student* student): student(student), average(0) {}
        Student* getStudent() const { return student; }
        int getStudentId() const;
        const vector<double>& getScores() const { return scores; }
        double getAverage() const { return average; }
        const string& getLetterGrade() const { return letterGrade; }
        void resetScores(int count);
        void setScore(int index, double score);
        double calculateAverage(const vector<Assessment*>& assessments);
        void setLetterGrade(const string& grade);
};
#endif
