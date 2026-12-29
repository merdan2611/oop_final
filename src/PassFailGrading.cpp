//152120241085 Anilmertsanli 28.12.2026
#include "PassFailGrading.h"
#include <string>
using namespace std;
string PassFailGrading::letterFor(double average , bool passed) const{
if(average>=60 && passed){
    return"YT";
}else{
    return "YZ";
}
}