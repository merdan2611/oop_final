//152120241085 Anilmertsanli 28.12.2026
#ifndef ASSESSMENT_H
#define ASSESSMENT_H
#include <string>
using namespace std;
class Assessment{
    private:
        string name;
        double weight;
    public:
        Assessment(string,double);
        virtual ~Assessment(){};
        string getName() const;
        double getWeight() const ;
        virtual double getMaxScore() const = 0;
        void validateScore(double);
        virtual double contribution(double) const =0;
        virtual bool isPassing(double);
};
#endif