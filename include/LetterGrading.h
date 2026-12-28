//152120241085 Anilmertsanli
#ifndef LETTERGRADING_H
#define LETTERGRADING_H
#include "include/GradingPolicy.h"
#include <string>
using namespace std;

class LetterGrading:public GradingPolicy{
    public:
        string letterFor(double ,bool);
};
#endif
