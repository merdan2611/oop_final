//152120241085 Anilmertsanli
#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H
#include <string>
#include "GradingPolicy.h"
using namespace std;

class PassFailGrading : public GradingPolicy{
    public:
    string letterFor(double , bool);
};

#endif