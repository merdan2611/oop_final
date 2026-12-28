//152120241085 Anilmertsanli
#include "include/Assessment.h"
#include <string>
using namespace std;

Assesment::Assesment(string name , double weight) : name(name){
    if(weight < 0 ){
        throw "Weight cannot be less than 0";
    }else {
        this->weight = weight;
    }
};
double Assesment::getWeight(){return weight;};
void Assesment::validateScore(double score){
if((score<0 || score>this->getMaxScore() ) ){
    throw "Score invalid";
}
}
bool Assesment::isPassing(double score){
    return true;
}