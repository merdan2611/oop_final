//152120241085 Anilmertsanli
#ifndef ASSESSMENT_H
#define ASSESSMENT_H
#include <string>
using namespace std;
class Assesment{
    private:
        string name;
        double weight;
    public:
        Assesment(string,double);
        virtual ~Assesment(){};
        double getWeight();
        virtual double getMaxScore() const = 0;
        void validateScore(double);
        virtual double contribution(double) const =0;
        bool isPassing(double);
};
#endif