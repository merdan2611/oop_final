//152120241085 Anilmertsanli 28.12.2026

#include "Project.h"

#include <string>
#include <stdexcept>

using namespace std;

Project::Project(string name , double weight , double bonusLimit):Assessment(name,weight),bonusLimit(bonusLimit){
    if(bonusLimit < 0){
        throw invalid_argument("Bonus limit cannot be less than 0");
    }
}
double Project::getMaxScore() const{
    return 100.0 + bonusLimit;
}
double Project::contribution(double score) const{
    return getWeight()*score/100; // bonus puan ortalamaya ek olarak girer
}