//152120241085 Anilmertsanli 28.12.2026
#ifndef LETTERGRADING_H
#define LETTERGRADING_H
#include "GradingPolicy.h"
#include <string>
using namespace std;

class LetterGrading:public GradingPolicy{
    public:
        string letterFor(double ,bool) const;
};
#endif
