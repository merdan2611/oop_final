// Yazar: Esra Dogan
// Tarih: 28.12.2026
// Açıklama: Assessment, Exam, Homework, Project ve GradingPolicy testleri.
#include <iostream>
#include <cmath>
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
bool same(double a, double b){ return fabs(a - b) < 0.0001; }

int main(){
    Exam midterm("Vize", 30), final("Final", 50, 40);
    Homework homework("Odev", 20, 10);
    Project project("Proje", 30, 10);

    check(same(midterm.contribution(70), 21), "Exam contribution: 70 -> 21");
    check(same(homework.contribution(8), 16), "Homework contribution: 8/10 -> 16");
    check(same(project.contribution(100), 30), "Project contribution: 100 -> 30");
    check(same(project.contribution(110), 33), "Project contribution: bonuslu 110 -> 33");

    check(!final.isPassing(39.99) && final.isPassing(40) && final.isPassing(100), "Final alt siniri 40");
    check(midterm.isPassing(0), "Alt siniri olmayan sinavda 0 gecerli");
    check(homework.isPassing(0) && project.isPassing(0), "Odev ve projede alt sinir yok");

    check(!throwsError([&]{ project.validateScore(110); }), "Projede 110 gecerli");
    check(throwsError([&]{ project.validateScore(110.01); }), "Projede 110.01 ret");
    check(throwsError([&]{ midterm.validateScore(-1); }), "Negatif not ret");
    check(throwsError([&]{ midterm.validateScore(100.5); }), "Sinavda 100.5 ret");
    check(throwsError([&]{ homework.validateScore(11); }), "Odevde 11/10 ret");

    check(throwsError([]{ Exam e("X", 0); }), "Agirlik 0 ret");
    check(throwsError([]{ Exam e("X", -5); }), "Negatif agirlik ret");
    check(throwsError([]{ Homework h("X", 10, 0); }), "maxScore 0 ret");
    check(throwsError([]{ Exam e("X", 10, 101); }), "minScore 101 ret");
    check(throwsError([]{ Project p("X", 10, -1); }), "Negatif bonus ret");

    LetterGrading letterGrading;
    PassFailGrading passFailGrading;
    const GradingPolicy& letter = letterGrading;
    const GradingPolicy& passFail = passFailGrading;
    const double limits[] = {100, 90, 89.99, 85, 84.99, 80, 79.99, 75, 74.99, 70, 69.99, 65, 64.99, 60, 59.99, 50, 49.99, 0};
    const string grades[] = {"AA", "AA", "BA", "BA", "BB", "BB", "CB", "CB", "CC", "CC", "DC", "DC", "DD", "DD", "FD", "FD", "FF", "FF"};
    for (int i = 0; i < 18; i++)
        check(letter.letterFor(limits[i], true) == grades[i], "Harf " + to_string(limits[i]) + " -> " + grades[i]);
    check(letter.letterFor(95, false) == "FF", "passed false -> FF");
    check(passFail.letterFor(60, true) == "YT" && passFail.letterFor(59.99, true) == "YZ", "YT/YZ siniri 60");
    check(passFail.letterFor(95, false) == "YZ", "passed false -> YZ");

    cout << failed << " test basarisiz" << endl;
    return failed == 0 ? 0 : 1;
}
