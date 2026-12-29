//152120241085 Anilmertsanli 28.12.2026
#include "Exam.h"

#include <string>
#include <stdexcept>
using namespace std;

Exam::Exam(string name , double weight ,double minScore ):Assessment(name,weight),minScore(minScore){
    if(minScore < 0 || minScore > 100){
        throw invalid_argument("Min score must be between 0 and 100");
    }
}
double Exam::getMaxScore()const{ 
    return 100.0;
}
bool Exam::isPassing(double score){
    if(score >= this->minScore){
        return true;
    }else {
        return false;
    }
}
double Exam::contribution(double score) const{
    return getWeight()*score /getMaxScore();

}