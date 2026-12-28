//152120241085 Anilmertsanli
#include "PassFailGrading.h"
#include <string>
using namespace std;
string PassFailGrading::letterFor(double average , bool passed){
if(average>=60 && passed){
    return"YT";
}else{
    return "YZ";
}
}