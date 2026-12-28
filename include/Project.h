//152120241085 Anilmertsanli
#ifndef PROJECT_H
#define PROJECT_H
#include <string>
#include "include/Assessment.h"
using namespace std;
class Project : public Assesment{
    private:
        double bonusLimit;
   public:
        Project(string,double,double);
        double getMaxScore();
        double contribution(double);    
};
#endif