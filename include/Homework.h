//152120241085 Anilmertsanli 28.12.2026
#ifndef HOMEWORK_H
#define HOMEWORK_H
#include <string>
#include "Assessment.h"
using namespace std ; 


class Homework: public Assessment{
    private:
        double maxScore;
    public:
    Homework(string ,double ,double);
    virtual ~Homework(){};
    double getMaxScore()const;
    double contribution(double) const;
};
#endif