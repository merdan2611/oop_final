//152120241085 Anilmertsanli
#ifndef EXAM_H
#define EXAM_H
#include <string>
#include "include/Assessment.h"
using namespace std;
class Exam : public Assessment{
    private:
        double minScore;
    public:
        Exam(string,double,double);
        double getMaxScore()const;
        double contribution(double);
        bool isPassing(double);    
};
#endif
