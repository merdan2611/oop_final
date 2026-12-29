// Yazar: Anil Mert Sanli
// Tarih: 28.12.2026
// Açıklama: Instructor ve Menu testleri.
#include <iostream>
#include <sstream>
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Menu.h"
using namespace std;

int failed = 0;
void check(bool ok, const string& text){
    cout << (ok ? "[OK]   " : "[HATA] ") << text << endl;
    if (!ok) failed++;
}
// Klavye yerine verilen girdiyle bir işlemi çalıştırır, ekrana yazılanı döndürür.
template <typename F>
string runWith(const string& input, F f){
    istringstream in(input);
    ostringstream out;
    streambuf* oldIn = cin.rdbuf(in.rdbuf());
    streambuf* oldOut = cout.rdbuf(out.rdbuf());
    f();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    cin.clear();
    return out.str();
}
bool contains(const string& text, const string& part){ return text.find(part) != string::npos; }

int main(){
    Department dept("Bilgisayar");
    Instructor* t1 = new Instructor(1, "Mehmet Yilmaz", "myilmaz", "1", "Dr.");
    Instructor* t2 = new Instructor(2, "Zeynep Arslan", "zarslan", "1", "Prof. Dr.");
    Student* s = new Student(1001, "Ali Kaya", "akaya", "1");
    dept.addUser(t1);
    dept.addUser(t2);
    dept.addUser(s);
    dept.addCourse(new Course(101, "NTP I", 4, 30, t1));
    dept.addCourse(new Course(201, "Fizik", 4, 30, t2));
    dept.enroll(s, 101);

    auto menu = [&]{ t1->showMenu(dept); };
    check(t1->getRole() == "Instructor" && t1->getTitle() == "Dr.", "Ogretim elemani bilgileri");
    string out = runWith("", [&]{ t1->printProperties(); });
    check(contains(out, "myilmaz") && contains(out, "Dr."), "printProperties");

    out = runWith("1\n8\n", menu);
    check(contains(out, "NTP I") && !contains(out, "Fizik"), "Yalnizca kendi dersleri");
    out = runWith("4\n201\n8\n", menu);
    check(contains(out, "Bu ders size ait degil."), "Baskasinin dersi ret");
    out = runWith("abc\n0\n99\n4\nabc\n4\n999\n8\n", menu);
    check(contains(out, "Gecersiz secim!") && contains(out, "Gecersiz giris!") && contains(out, "Ders bulunamadi!")
        && contains(out, "Oturumu kapat.\n"), "Hatali girislerde menu devam eder");
    out = runWith("4\n", menu);
    check(contains(out, "Gecersiz giris!"), "Girdi bitince menu kapanir");

    // Değerlendirme ekleme: boşluklu ad, reddedilen ağırlık
    out = runWith("2\n101\n1\nVize Sinavi\n30\n0\n2\n101\n2\nOdev\n20\n10\n2\n101\n3\nProje\n60\n10\n2\n101\n2\nSifir\n10\n0\n8\n", menu);
    check(contains(out, "Total weight cant pass 100."), "100'u asan proje ret");
    check(contains(out, "Max score must be greater than 0"), "maxScore 0 ret");
    out = runWith("3\n101\n1\n4\n101\n8\n", menu);
    check(contains(out, "Total weight must be 100"), "Toplam 50 iken not girisi ret");

    // Baştan sona: politika, not girişi, kesinleştirme, liste
    out = runWith("2\n101\n1\nFinal\n50\n40\n4\n101\n5\n101\n1001\n0\n70\n5\n101\n1001\n1\n80\n5\n101\n1001\n1\n8\n5\n101\n1001\n2\n60\n6\n101\n7\n101\n3\n101\n2\n8\n", menu);
    check(contains(out, "Score invalid"), "Odevde 80/10 ret");
    check(contains(out, "Vize Sinavi") && contains(out, "67.00     DC"), "Not listesi 67.00 DC");
    check(contains(out, "Grading policy can only be changed"), "Finalized derste politika ret");

    // Ana menü nesnesi
    Menu mainMenu("Ana Menu");
    mainMenu.addItem("Giris yap");
    mainMenu.addItem("Cikis");
    int choice = 0;
    out = runWith("", [&]{ mainMenu.print(); });
    check(contains(out, "1. Giris yap") && contains(out, "2. Cikis"), "Menu yazdirma");
    out = runWith("abc\n0\n3\n1\n", [&]{ choice = mainMenu.readChoice(); });
    check(choice == 1 && contains(out, "Gecersiz secim!"), "Menu gecerli secime kadar sorar");
    runWith("", [&]{ choice = mainMenu.readChoice(); });
    check(choice == 2, "Girdi bitince cikis secilir");

    cout << failed << " test basarisiz" << endl;
    return failed == 0 ? 0 : 1;
}
