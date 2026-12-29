//152120241085 Anilmertsanli
#include "include/Assessment.h"
#include <string>
using namespace std;

Assessment::Assessment(string name , double weight) : name(name){
    if(weight < 0 ){
        throw "Weight cannot be less than 0";
    }else {
        this->weight = weight;
    }
};
double Assessment::getWeight()const{return weight;};
void Assessment::validateScore(double score){
if((score<0 || score>this->getMaxScore() ) ){
    throw "Score invalid";
}
}
bool Assessment::isPassing(double score){
    return true;
}