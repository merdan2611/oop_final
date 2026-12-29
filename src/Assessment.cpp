//152120241085 Anilmertsanli 28.12.2026
#include "Assessment.h"
#include <string>
#include <stdexcept>
using namespace std;

Assessment::Assessment(string name , double weight) : name(name){
    if(weight <= 0 ){
        throw invalid_argument("Weight must be greater than 0");
    }else {
        this->weight = weight;
    }
};
string Assessment::getName()const{return name;};
double Assessment::getWeight()const{return weight;};
void Assessment::validateScore(double score){
if((score<0 || score>this->getMaxScore() ) ){
    throw invalid_argument("Score invalid");
}
}
bool Assessment::isPassing(double){
    return true;
}