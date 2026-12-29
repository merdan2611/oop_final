//152120241085 Anilmertsanli
#ifndef GRADINGPOLICY
#define GRADINGPOLICY
#include <string>
using namespace std;
class GradingPolicy{
    public:
    GradingPolicy();
    virtual string letterFor(double,bool) const = 0;
};
#endif 