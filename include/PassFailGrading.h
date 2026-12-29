//152120241085 Anilmertsanli 28.12.2026
#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H
#include <string>
#include "GradingPolicy.h"
using namespace std;

class PassFailGrading : public GradingPolicy{
    public:
    string letterFor(double , bool) const;
};

#endif