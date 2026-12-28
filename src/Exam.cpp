//152120241085 Anilmertsanli
#include "include/Exam.h"

#include <string>
using namespace std;

Exam::Exam(string name , double weight ,double minScore = 0 ):Assessment(name,weight),minScore(minScore){};
double Exam::getMaxScore()const{ 
    return 100.0;
}
bool Exam::isPassing(double score){
    if(score<getMaxScore() && score > this->minScore){
        return true;
    }else {
        return false;
    }
}
double Exam::contribution(double score){
    return getWeight()*score /getMaxScore();

}