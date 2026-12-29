#include <iostream>
#include <string>
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"
using namespace std;

// 2 öğretim elemanı, 5 öğrenci ve 4 ders ekler. Kullanıcıları ve dersleri Department siler.
void loadSampleData(Department& dept, GradingPolicy* letter, GradingPolicy* passFail){
    Instructor* i1 = new Instructor(1, "Mehmet Yilmaz", "myilmaz", "12345", "Dr.");
    Instructor* i2 = new Instructor(2, "Zeynep Arslan", "zarslan", "12345", "Prof. Dr.");
    dept.addUser(i1);
    dept.addUser(i2);

    Student* s1 = new Student(1001, "Ali Kaya", "akaya", "12345");
    Student* s2 = new Student(1002, "Ayse Demir", "ademir", "12345");
    Student* s3 = new Student(1003, "Can Ozturk", "cozturk", "12345");
    Student* s4 = new Student(1004, "Elif Sahin", "esahin", "12345");
    Student* s5 = new Student(1005, "Burak Celik", "bcelik", "12345", 8); // kredi sınırını denemek için
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    Course* c1 = new Course(101, "Nesne Tabanli Programlama I", 4, 30, i1);
    dept.addCourse(c1);
    c1->setPolicy(letter);
    c1->addAssessment(new Exam("Vize", 30));
    c1->addAssessment(new Homework("Odev", 20, 10));
    c1->addAssessment(new Exam("Final", 50, 40));

    Course* c2 = new Course(102, "Veri Yapilari", 5, 2, i1); // kapasitesi 2, dolu ders örneği
    dept.addCourse(c2);
    c2->setPolicy(letter);
    c2->addAssessment(new Exam("Vize", 30));
    c2->addAssessment(new Project("Proje", 30, 10));
    c2->addAssessment(new Exam("Final", 40, 35));

    Course* c3 = new Course(103, "Teknik Ingilizce", 2, 40, i2);
    dept.addCourse(c3);
    c3->setPolicy(passFail);
    c3->addAssessment(new Exam("Vize", 40));
    c3->addAssessment(new Homework("Odev", 10, 20));
    c3->addAssessment(new Exam("Final", 50));

    Course* c4 = new Course(104, "Web Programlama", 3, 25, i2); // toplam ağırlık 90, 10 daha eklenebilir
    dept.addCourse(c4);
    c4->setPolicy(letter);
    c4->addAssessment(new Exam("Vize", 30));
    c4->addAssessment(new Homework("Odev", 20, 100));
    c4->addAssessment(new Project("Proje", 40, 20));

    dept.enroll(s1, 101);
    dept.enroll(s2, 101);
    dept.enroll(s2, 102);
    dept.enroll(s3, 102);
    dept.enroll(s4, 103);
    dept.enroll(s5, 101);
}

int main(){
    // Politikaları dersler ortak kullanır; dept'ten önce tanımlandıkları için ondan sonra silinirler.
    LetterGrading letter;
    PassFailGrading passFail;
    Department dept("Bilgisayar Muhendisligi");
    try{
        loadSampleData(dept, &letter, &passFail);
    }catch(const exception& e){
        cout << "Ornek veriler yuklenemedi: " << e.what() << endl;
        return 1;
    }

    Menu mainMenu("Ana Menu");
    mainMenu.addItem("Giris yap");
    mainMenu.addItem("Dersleri listele");
    mainMenu.addItem("Cikis");

    int choice = 0;
    while (choice != 3){
        mainMenu.print();
        choice = mainMenu.readChoice();
        try{
            if (choice == 1){
                string username, password;
                cout << "Kullanici adini giriniz: ";
                cin >> username;
                cout << "Sifreyi giriniz: ";
                cin >> password;
                User* user = dept.login(username, password);
                cout << "Hos geldiniz, " << user->getName() << " (" << user->getRole() << ")\n";
                user->showMenu(dept); // polymorphism: kullanıcının kendi menüsü açılır
            }else if (choice == 2){
                dept.listCourses();
            }
        }catch(const exception& e){
            cout << "Hata: " << e.what() << endl;
        }
    }
    return 0;
}
