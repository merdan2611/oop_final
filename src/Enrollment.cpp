//152120251122 Merdan Annageldiyev 28.12.2026
#include "Enrollment.h"
#include "Student.h"
#include <vector>
#include <cmath>
#include <stdexcept>
using namespace std;

int Enrollment::getStudentId() const {
    return student->getID();
}

// Not girişi başlarken her değerlendirme için bir 0 koyar (girilmemiş not 0 sayılır).
void Enrollment::resetScores(int count) {
    scores.assign(count, 0);
}

void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= (int)scores.size()) {
        throw std::out_of_range("Index out of range");
    }
    scores[index] = score;
}

// Ortalama = contribution(score) toplamı; 100'ü geçerse 100 alınır, iki ondalığa yuvarlanır.
double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double sum = 0;
    for (size_t i = 0; i < assessments.size() && i < scores.size(); ++i) {
        sum += assessments[i]->contribution(scores[i]);
    }
    if (sum > 100)
        sum = 100;
    average = round(sum * 100 + 0.000001) / 100; // küçük pay: 34.995 double'da 34.99499... olabilir
    return average;
}

void Enrollment::setLetterGrade(const string& grade) {
    letterGrade = grade;
}
