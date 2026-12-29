//152120241085 Anilmertsanli 28.12.2026
#ifndef PROJECT_H
#define PROJECT_H
#include <string>
#include "Assessment.h"
using namespace std;
class Project : public Assessment{
    private:
        double bonusLimit;
   public:
        Project(string,double,double = 0);
        double getMaxScore() const;
        double contribution(double) const;    
};
#endif