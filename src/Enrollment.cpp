//152120251122 Merdan Annageldiyev 28.12.2026
#include "Enrollment.h"
#include <vector>
#include <stdexcept>
using namespace std;

void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= scores.size()) {
        throw std::out_of_range("Index out of range");
    }
    scores[index] = score;
    calculateAverage();
}

void Enrollment::calculateAverage(const vector<double>& assessments) {
    if (!assessments.empty()) {
        double sum = 0;
        for (double s : assessments) {
            sum += s;
        }
        average = sum / assessments.size();
    }
}

void Enrollment::setLetterGrade(const string& grade) {
    letterGrade = grade;
}