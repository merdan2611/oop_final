//152120241085 Anilmertsanli
#include "include/Homework.h"
#include <string>
using namespace std;

Homework::Homework(string name , double weight , double maxScore) : Assessment(name,weight) , maxScore(maxScore){};

double Homework::contribution(double score){
    return getWeight()*score / maxScore;
}
double Homework::getMaxScore() const{
    return maxScore;
}