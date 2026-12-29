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

using namespace std;


Instructor::Instructor(int userID, string name,string username, string password,string title)
: User(userID,name,username,password) , title(title){}

string Instructor::getRole(){
    return "Instructor";
}

string Instructor::getTitle()const{
    return title;
}

void Instructor::showMenu(Department& dept){
    int choice;
    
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
    cin>>choice;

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
            cin>>courseID;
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
            cin>>type;
            if(type < 1 || type > 3){
                cout<<"Gecersiz tip!"<<endl;
                break;
            }

            cout<<"Ad: ";
            cin>>name;
            cout<<"Agirlik: ";
            cin>>weight;

            if(type == 1){
                double minScore;
                cout<<"Gecme notu: ";
                cin>>minScore;
                c->addAssessment(new Exam(name, weight, minScore));
                break;
            }

            if(type == 2){
                double maxScore;
                cout<<"Max not: ";
                cin>>maxScore;
                c->addAssessment(new Homework(name, weight, maxScore));
                break;
            }

            double bonusLimit;
            cout<<"Bonus limiti: ";
            cin>>bonusLimit;
            c->addAssessment(new Project(name, weight, bonusLimit));
            break;
        }

        case 3: {
            int courseID, policyType;
            cout<<"Ders ID: ";
            cin>>courseID;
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
            cin>>policyType;

            if(policyType == 1){
                c->setPolicy(new LetterGrading());
                cout<<"Politika Harf Notu olarak degistirildi."<<endl;
            }else if(policyType == 2){
                c->setPolicy(new PassFailGrading());
                cout<<"Politika Gecti/Kaldi olarak degistirildi."<<endl;
            }else{
                cout<<"Gecersiz secim!"<<endl;
            }
            break;    
          }

        case 4:{
            int courseID;
            cout<<"Ders ID: ";
            cin>>courseID;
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
            cin >> courseID;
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
            cin>>studentID;
            cout<<"Degerlendirme indexi: ";
            cin>>assessmentIndex;
            cout<<"Not: ";
            cin>>score;

            c->enterScore(studentID, assessmentIndex, score);
            break;
        }
        case 6:{
            int courseID;
    
            cout<<"Ders ID: ";
            cin>>courseID;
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
            cin>>courseID;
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
    }while(choice != 8);
}

void Instructor::printProperties() {
    cout<<"ID: "<<getID()<<endl;
    cout<<"Ad: "<<getName()<<endl;
    cout<<"Kullanici Adi: "<<getUsername()<<endl;
    cout<<"Unvan: "<<getTitle()<<endl;
    cout<<"Rol: "<<getRole()<< endl;
}
    