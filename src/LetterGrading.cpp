//152120241085 Anilmertsanli
#include "LetterGrading.h"
string LetterGrading::letterFor(double avarage , bool passed){
    if(!passed) {return "FF";}else{
        if(avarage<=100 && avarage>=90){
            return "AA";
        }else if(avarage<90 && avarage>=85){
            return "BA";
        }else if(avarage<85 && avarage>= 80){
            return "BB";
        }else if(avarage<80 && avarage>=75){
return "CB";
        }else if(avarage<75 && avarage>=70){
return "CC";
        }else if(avarage<70 && avarage>=65){
return "DC";
        }else if(avarage<65 && avarage>=60){
return "DD";
        }else if(avarage<60 && avarage>=50){
return "FD";
        }else if (avarage<50){
            return"FF";
        }
    }
}