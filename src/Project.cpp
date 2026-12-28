//152120241085 Anilmertsanli

#include "include/Project.h"

#include <string>

using namespace std;

Project::Project(string name , double weight , double bonusLimit = 0):Assessment(name,weight),bonusLimit(bonusLimit){};
double Project::getMaxScore() const{
    return 100.0 + bonusLimit;
}
double Project::contribution(double score){
    return getWeight()*score/getMaxScore();
}