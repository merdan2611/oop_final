// Yazar: Esra Doğan
// Tarih: 29.12.2026
// Açıklama: Instructor sınıfının metod tanımları ve öğretim elemanı menüsü.

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>

using namespace std;

// Sayı okur. Harf girilirse cin'i temizler ve hata fırlatır; hatayı menü yakalar.
template <typename T>
void readNumber(T& value){
    if(!(cin>>value)){
        if(!cin.eof()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        throw runtime_error("Gecersiz giris!");
    }
}

// Ders değerlendirmeyi reddederse nesneyi siler ve hatayı menüye iletir.
static void addToCourse(Course* c, Assessment* a){
    try{
        c->addAssessment(a);
    }catch(...){
        delete a;
        throw;
    }
}


Instructor::Instructor(int userID, string name,string username, string password,string title)
: User(userID,name,username,password) , title(title){}

string Instructor::getRole(){
    return "Instructor";
}

string Instructor::getTitle()const{
    return title;
}

void Instructor::showMenu(Department& dept){
    int choice = 0;
    // Politikalar dersler arasında ortak kullanılır, bu yüzden tek birer nesne yeterlidir.
    static LetterGrading letterGrading;
    static PassFailGrading passFailGrading;
    
    do{
    cout<<"Ogretim Elemani Menusu"<<endl;
    cout<<"1. Derslerimi göster"<<endl;
    cout<<"2. Değerlendirme ekle"<<endl;
    cout<<"3. Notlandirma politikasini değiştir"<<endl;
    cout<<"4. Not girişini başlat"<<endl;
    cout<<"5. Not gir"<<endl;
    cout<<"6. Notlari kesinleştir"<<endl;
    cout<<"7. Not listesini göster"<<endl;
    cout<<"8. Oturumu kapat"<<endl;
    cout<<"Seciminiz: ";
    if(!(cin>>choice)){
        if(cin.eof()) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Gecersiz secim!\n";
        choice = 0;
        continue;
    }

    try{
    switch(choice){
        case 1: {

            int count = 0;
            for (Course* c : dept.getCourses()) {
                if (c->getInstructor() == this) {
                    c->printProperties(); 
                    count++;
                }
            }
            if (count == 0) {
                cout << "Henuz size atanmis bir ders yok." << endl;
            }
        break;
        }
        
            
        case 2: {
            int courseID;
            int type;
            string name;
            double weight;

            cout<<"Ders ID: ";
            readNumber(courseID);
            Course* c = dept.findCourse(courseID);

            if(!c){
                cout<<"Ders bulunamadi\n";
                break;
            }

            if(c->getInstructor() != this){
                cout<<"Bu ders size ait degil."<<endl;
                break;
            }

            cout<<"Tip (1: Sinav, 2: Odev, 3: Proje): ";
            readNumber(type);
            if(type < 1 || type > 3){
                cout<<"Gecersiz tip!"<<endl;
                break;
            }

            cout<<"Ad: ";
            getline(cin >> ws, name);
            cout<<"Agirlik: ";
            readNumber(weight);

            if(type == 1){
                double minScore;
                cout<<"Gecme notu: ";
                readNumber(minScore);
                addToCourse(c, new Exam(name, weight, minScore));
                break;
            }

            if(type == 2){
                double maxScore;
                cout<<"Max not: ";
                readNumber(maxScore);
                addToCourse(c, new Homework(name, weight, maxScore));
                break;
            }

            double bonusLimit;
            cout<<"Bonus limiti: ";
            readNumber(bonusLimit);
            addToCourse(c, new Project(name, weight, bonusLimit));
            break;
        }

        case 3: {
            int courseID, policyType;
            cout<<"Ders ID: ";
            readNumber(courseID);
            Course* c = dept.findCourse(courseID);
            if(!c){
                cout<<"Ders bulunamadi!"<<endl;
                break;
            }

            if(c->getInstructor() != this){
                cout<<"Bu ders size ait degil."<<endl;
                break;
            }

            cout<<"1: Harf Notu, 2: Gecti/Kaldi: ";
            readNumber(policyType);

            if(policyType == 1){
                c->setPolicy(&letterGrading);
                cout<<"Politika Harf Notu olarak degistirildi."<<endl;
            }else if(policyType == 2){
                c->setPolicy(&passFailGrading);
                cout<<"Politika Gecti/Kaldi olarak degistirildi."<<endl;
            }else{
                cout<<"Gecersiz secim!"<<endl;
            }
            break;    
          }

        case 4:{
            int courseID;
            cout<<"Ders ID: ";
            readNumber(courseID);
            Course* c = dept.findCourse(courseID);
            if(c){
                if(c->getInstructor() != this){
                    cout<<"Bu ders size ait degil."<<endl;
                    break;
                }
                c->startGrading();
            }else{
                cout<<"Ders bulunamadi\n";
            }
            break;
        }

        case 5:{
            int courseID, studentID, assessmentIndex;
            double score;

            cout << "Ders ID: ";
            readNumber(courseID);
            Course* c = dept.findCourse(courseID);
            if(!c){
                cout<<"Ders bulunamadi\n";
                break;
            }

            if(c->getInstructor() != this){
                cout<<"Bu ders size ait degil."<<endl;
                break;
            }

            cout<<"Ogrenci ID: ";
            readNumber(studentID);
            cout<<"Degerlendirme indexi (0'dan baslar): ";
            readNumber(assessmentIndex);
            cout<<"Not: ";
            readNumber(score);

            c->enterScore(studentID, assessmentIndex, score);
            break;
        }
        case 6:{
            int courseID;
    
            cout<<"Ders ID: ";
            readNumber(courseID);
            Course* c = dept.findCourse(courseID);
            if(!c){
                cout<<"Ders bulunamadi\n";
                break;
            }else{
            if(c->getInstructor() != this){
                cout<<"Bu ders size ait degil."<<endl;
                break;
            }
            c->finalizeGrades();
        }
            break;
        }
        case 7:{
            int courseID;
    
            cout<<"Ders ID: ";
            readNumber(courseID);
            Course* c = dept.findCourse(courseID);
            if(!c){
                cout<<"Ders bulunamadi\n";
                break;
            }else{
            if(c->getInstructor() != this){
                cout<<"Bu ders size ait degil."<<endl;
                break;
            }
            c->printGradeList();
            }
            break;
        }
        case 8:
            cout<<"Oturumu kapat.\n";
            break;
        default:
            cout<<"Gecersiz secim!\n";
            break;
        }
    }catch(const exception& e){
        cout<<"Hata: "<<e.what()<<endl;
    }
    }while(choice != 8);
}

void Instructor::printProperties() {
    cout<<"ID: "<<getID()<<endl;
    cout<<"Ad: "<<getName()<<endl;
    cout<<"Kullanici Adi: "<<getUsername()<<endl;
    cout<<"Unvan: "<<getTitle()<<endl;
    cout<<"Rol: "<<getRole()<< endl;
}
    