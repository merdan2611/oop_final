//152120241085 Anilmertsanli 28.12.2026
#include "Homework.h"
#include <string>
#include <stdexcept>
using namespace std;

Homework::Homework(string name , double weight , double maxScore) : Assessment(name,weight) , maxScore(maxScore){
    if(maxScore <= 0){
        throw invalid_argument("Max score must be greater than 0");
    }
}

double Homework::contribution(double score) const{
    return getWeight()*score / maxScore;
}
double Homework::getMaxScore() const{
    return maxScore;
}