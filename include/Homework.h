//152120241085 Anilmertsanli
#ifndef HOMEWORK_H
#define HOMEWORK_H
#include <string>
#include "include/Assessment.h"
using namespace std ; 


class Homework: public Assessment{
    private:
        double maxScore;
    public:
    Homework(string ,double ,double);
    virtual ~Homework(){};
    double getMaxScore()const;
    double contribution(double);
};
#endif