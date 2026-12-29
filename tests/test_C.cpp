// Yazar: Yusuf Bayram
// Tarih: 28.12.2026
// Açıklama: User, Student ve Department testleri.
#include <iostream>
#include <sstream>
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "LetterGrading.h"
using namespace std;

int failed = 0;
void check(bool ok, const string& text){
    cout << (ok ? "[OK]   " : "[HATA] ") << text << endl;
    if (!ok) failed++;
}
// Verilen işlem exception fırlatıyorsa true döndürür.
template <typename F>
bool throwsError(F f){
    try{ f(); }catch(const exception&){ return true; }
    return false;
}
// Klavye yerine verilen girdiyle menüyü çalıştırır, ekrana yazılanı döndürür.
string runMenu(User* user, Department& dept, const string& input){
    istringstream in(input);
    ostringstream out;
    streambuf* oldIn = cin.rdbuf(in.rdbuf());
    streambuf* oldOut = cout.rdbuf(out.rdbuf());
    user->showMenu(dept);
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    cin.clear();
    return out.str();
}
bool contains(const string& text, const string& part){ return text.find(part) != string::npos; }

int main(){
    LetterGrading letter;
    Department dept("Bilgisayar");
    Instructor* teacher = new Instructor(1, "Mehmet Yilmaz", "myilmaz", "1", "Dr.");
    Student* s = new Student(1001, "Ali Kaya", "akaya", "12345", 8);
    dept.addUser(teacher);
    dept.addUser(s);
    Course* c1 = new Course(101, "NTP I", 4, 30, teacher);
    dept.addCourse(c1);
    dept.addCourse(new Course(102, "Veri Yapilari", 5, 30, teacher));
    dept.addCourse(new Course(103, "Ingilizce", 4, 30, teacher));

    // Giriş ve arama
    check(dept.login("akaya", "12345") == s, "Dogru giris");
    check(throwsError([&]{ dept.login("akaya", "yanlis"); }), "Yanlis sifre ret");
    check(s->getUsername() == "akaya" && s->getRole() == "Student" && s->getMaxCredits() == 8, "Ogrenci bilgileri");
    check(dept.findCourse(101) == c1 && dept.getCourses().size() == 3, "Ders bulundu");
    check(throwsError([&]{ dept.findCourse(999); }), "Olmayan ders bildirildi");
    Student sameID(1001, "Baska", "baska", "1");
    check(throwsError([&]{ dept.addUser(&sameID); }), "Ayni kullanici ID'si ret");
    Course sameCourse(101, "Baska", 1, 1, teacher);
    check(throwsError([&]{ dept.addCourse(&sameCourse); }), "Ayni ders ID'si ret");

    // Kredi sınırı
    dept.enroll(s, 101);
    check(dept.totalCredits(1001) == 4, "Toplam kredi 4");
    check(throwsError([&]{ dept.enroll(s, 102); }) && dept.totalCredits(1001) == 4, "4+5 > 8 ret, toplam ayni");
    dept.enroll(s, 103);
    check(dept.totalCredits(1001) == 8, "Sinira esit kredi kabul");
    c1->drop(1001);
    check(dept.totalCredits(1001) == 4, "Birakinca kredi duser");

    // Öğrenci menüsü
    string out = runMenu(s, dept, "2\n101\n5\n");
    check(contains(out, "Toplam kredi: 8/8"), "Menuden kayit");
    out = runMenu(s, dept, "abc\n9\n2\nxyz\n2\n999\n3\n102\n5\n");
    check(contains(out, "Gecersiz secim!") && contains(out, "Gecersiz ders kimligi!") && contains(out, "Ders bulunamadi!")
        && contains(out, "Student not found"), "Hatali girislerde menu devam eder");
    out = runMenu(s, dept, "9\n5\n");
    check(contains(out, "Gecersiz secim!"), "9 secimi uyari verir");
    out = runMenu(s, dept, "4\n");
    check(contains(out, "not entered yet"), "Open derste not yok; girdi bitince menu kapanir");

    c1->addAssessment(new Exam("Vize", 40));
    c1->addAssessment(new Exam("Final", 60));
    c1->setPolicy(&letter);
    c1->startGrading();
    c1->enterScore(1001, 0, 80);
    c1->enterScore(1001, 1, 90);
    out = runMenu(s, dept, "4\n5\n");
    check(contains(out, "Vize: 80.00") && !contains(out, "Letter"), "Grading iken notlar gorunur, harf yok");
    c1->finalizeGrades();
    out = runMenu(s, dept, "4\n5\n");
    check(contains(out, "Average: 86.00, Letter: BA"), "Ogrenci ortalamasini ve harfini gorur");

    cout << failed << " test basarisiz" << endl;
    return failed == 0 ? 0 : 1;
}
