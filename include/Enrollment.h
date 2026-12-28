//152120251122 Merdan Annageldiyev 28.12.2026
#ifndef ENROLLMENT_H
#define ENROLLMENT_H
#include <string>
#include <vector>
class Enrollment{
    private:
        Student* student;
        vector<double> scores;
        double average;
        string letterGrade;
    public:
        Enrollment(Student* student, double score): student(student), scores(1, score), average(score) {}
        Student* getStudent() const { return student; }
        const vector<double>& getScores() const { return scores; }
        double getAverage() const { return average; }
        void setLetterGrade(const string& grade) { letterGrade = grade; }
        const string& getLetterGrade() const { return letterGrade; }
        void setScore(int index, double score) {

        }void calculateAverage(const vector<double>& assessments) {
            
        }
};
#endif