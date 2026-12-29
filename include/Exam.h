//152120241085 Anilmertsanli 28.12.2026
#ifndef EXAM_H
#define EXAM_H
#include <string>
#include "Assessment.h"
using namespace std;
class Exam : public Assessment{
    private:
        double minScore;
    public:
        Exam(string,double,double = 0);
        double getMaxScore()const;
        double contribution(double) const;
        bool isPassing(double);    
};
#endif
