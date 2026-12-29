// Yazar: Merdan Annageldiyev
// Tarih: 28.12.2026
// Açıklama: Course ve Enrollment testleri.
#include <iostream>
#include <sstream>
#include <cmath>
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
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
// Verilen işlemin ekrana yazdığını string olarak döndürür.
template <typename F>
string outputOf(F f){
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    f();
    cout.rdbuf(old);
    return out.str();
}
bool contains(const string& text, const string& part){ return text.find(part) != string::npos; }

int main(){
    Instructor teacher(1, "Mehmet Yilmaz", "myilmaz", "1", "Dr.");
    Student s1(1001, "Ali Kaya", "akaya", "1"), s2(1002, "Ayse Demir", "ademir", "1"), s3(1003, "Can Ozturk", "cozturk", "1");
    LetterGrading letter;
    PassFailGrading passFail;

    // Kayıt kuralları
    Course c(101, "NTP I", 4, 2, &teacher);
    check(c.getID() == 101 && c.getCredits() == 4 && c.getInstructor() == &teacher, "Ders bilgileri");
    c.enroll(&s1);
    check(throwsError([&]{ c.enroll(&s1); }), "Ayni derse ikinci kayit ret");
    c.enroll(&s2);
    check(throwsError([&]{ c.enroll(&s3); }) && !c.hasStudent(1003), "Dolu derse kayit ret");
    c.drop(1002);
    check(!c.hasStudent(1002), "Ders birakildi");
    check(throwsError([&]{ c.drop(1002); }), "Kayitli olmayan ogrenci birakamaz");
    c.enroll(&s2);
    check(c.hasStudent(1002), "Bosalan yere kayit");
    check(throwsError([&]{ c.enroll(nullptr); }), "nullptr ogrenci ret");

    // Ağırlık ve politika kuralları
    c.addAssessment(new Exam("Vize", 30));
    c.addAssessment(new Homework("Odev", 20, 10));
    check(throwsError([&]{ c.startGrading(); }), "Toplam 50 iken not girisi ret");
    Exam tooHeavy("Fazla", 50.5);
    check(throwsError([&]{ c.addAssessment(&tooHeavy); }), "Toplam 100'u asan degerlendirme ret");
    c.addAssessment(new Exam("Final", 50, 40));
    check(throwsError([&]{ c.startGrading(); }), "Politika yokken not girisi ret");
    c.setPolicy(&letter);
    check(throwsError([&]{ c.enterScore(1001, 0, 70); }), "Open iken not girisi ret");
    check(throwsError([&]{ c.finalizeGrades(); }), "Open iken kesinlestirme ret");
    check(throwsError([&]{ c.printGradeList(); }), "Open iken not listesi ret");

    // Grading durumu
    c.startGrading();
    Exam extra("Ek", 1);
    check(throwsError([&]{ c.addAssessment(&extra); }), "Grading iken degerlendirme ret");
    check(throwsError([&]{ c.setPolicy(&passFail); }), "Grading iken politika ret");
    check(throwsError([&]{ c.enroll(&s3); }) && throwsError([&]{ c.drop(1001); }), "Grading iken kayit ve birakma ret");
    check(throwsError([&]{ c.startGrading(); }), "Ikinci kez startGrading ret");
    c.enterScore(1001, 0, 70);
    c.enterScore(1001, 1, 8);
    c.enterScore(1001, 2, 60);
    check(throwsError([&]{ c.enterScore(1001, 1, 11); }), "Gecersiz not ret");
    check(throwsError([&]{ c.enterScore(1001, 3, 50); }) && throwsError([&]{ c.enterScore(1001, -1, 50); }), "Gecersiz index ret");
    check(throwsError([&]{ c.enterScore(9999, 0, 50); }), "Olmayan ogrenci ret");
    check(contains(outputOf([&]{ c.printStudentGrades(1001); }), "Odev: 8.00"), "Reddedilen not eski notu degistirmedi");
    c.enterScore(1002, 0, 85);
    c.enterScore(1002, 1, 10);
    c.enterScore(1002, 2, 35);

    // Kesinleştirme: PDF'teki örnek
    c.finalizeGrades();
    string list = outputOf([&]{ c.printGradeList(); });
    cout << list;
    check(contains(list, "67.00     DC"), "70, 8, 60 -> 67.00 DC");
    check(contains(list, "63.00     FF"), "Final 35 < 40 -> 63.00 FF");
    check(throwsError([&]{ c.enterScore(1001, 0, 90); }) && throwsError([&]{ c.finalizeGrades(); }), "Finalized iken degisiklik ret");

    // Ortalama 100'ü geçemez, girilmemiş not 0 sayılır, YT/YZ
    Course bonus(102, "Bonus", 3, 5, &teacher);
    bonus.addAssessment(new Project("Proje", 100, 10));
    bonus.setPolicy(&passFail);
    bonus.enroll(&s1);
    bonus.enroll(&s2);
    bonus.startGrading();
    bonus.enterScore(1001, 0, 110);
    bonus.finalizeGrades();
    list = outputOf([&]{ bonus.printGradeList(); });
    check(contains(list, "100.00    YT"), "Bonusla 110 -> 100.00 YT");
    check(contains(list, "0.00      YZ"), "Girilmemis not 0 -> YZ");

    // Ondalıklı ağırlıklar ve iki ondalığa yuvarlama
    Course decimal(103, "Ondalik", 3, 5, &teacher);
    decimal.addAssessment(new Exam("A", 19.7));
    decimal.addAssessment(new Exam("B", 22.5));
    decimal.addAssessment(new Exam("C", 22.6));
    decimal.addAssessment(new Exam("D", 35.2));
    decimal.setPolicy(&letter);
    check(!throwsError([&]{ decimal.startGrading(); }), "19.7+22.5+22.6+35.2 = 100 kabul");

    vector<Assessment*> half;
    Exam a("A", 50), b("B", 50);
    half.push_back(&a);
    half.push_back(&b);
    Enrollment e(&s1);
    e.resetScores(2);
    e.setScore(0, 80);
    e.setScore(1, 99.99); // 40 + 49.995 = 89.995
    check(fabs(e.calculateAverage(half) - 90) < 0.0001 && letter.letterFor(e.getAverage(), true) == "AA", "89.995 -> 90.00 AA");
    check(throwsError([&]{ e.setScore(2, 10); }), "Enrollment gecersiz index ret");

    cout << failed << " test basarisiz" << endl;
    return failed == 0 ? 0 : 1;
}
