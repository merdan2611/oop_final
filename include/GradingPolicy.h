//152120241085 Anilmertsanli 28.12.2026
#ifndef GRADINGPOLICY
#define GRADINGPOLICY
#include <string>
using namespace std;
class GradingPolicy{
    public:
    GradingPolicy();
    virtual ~GradingPolicy(){};
    virtual string letterFor(double,bool) const = 0;
};
#endif 