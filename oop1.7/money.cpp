#include "money.h"
#include <iostream>

using namespace std;

Money::Money() { Init(); }

bool Money::setB500(int v) { if(v>=0) { b500=v; return true; } return false; }
bool Money::setB200(int v) { if(v>=0) { b200=v; return true; } return false; }
bool Money::setB100(int v) { if(v>=0) { b100=v; return true; } return false; }
bool Money::setB50(int v)  { if(v>=0) { b50=v; return true; } return false; }
bool Money::setB20(int v)  { if(v>=0) { b20=v; return true; } return false; }
bool Money::setB10(int v)  { if(v>=0) { b10=v; return true; } return false; }
bool Money::setB5(int v)   { if(v>=0) { b5=v; return true; } return false; }
bool Money::setB2(int v)   { if(v>=0) { b2=v; return true; } return false; }
bool Money::setB1(int v)   { if(v>=0) { b1=v; return true; } return false; }
bool Money::setC50(int v)  { if(v>=0) { c50=v; return true; } return false; }
bool Money::setC25(int v)  { if(v>=0) { c25=v; return true; } return false; }
bool Money::setC10(int v)  { if(v>=0) { c10=v; return true; } return false; }
bool Money::setC5(int v)   { if(v>=0) { c5=v; return true; } return false; }
bool Money::setC2(int v)   { if(v>=0) { c2=v; return true; } return false; }
bool Money::setC1(int v)   { if(v>=0) { c1=v; return true; } return false; }

bool Money::Init(int n500, int n200, int n100, int n50, int n20, int n10, int n5, int n2, int n1,
                 int k50, int k25, int k10, int k5, int k2, int k1) {
    return setB500(n500) && setB200(n200) && setB100(n100) && setB50(n50) && setB20(n20) &&
           setB10(n10) && setB5(n5) && setB2(n2) && setB1(n1) && setC50(k50) && setC25(k25) &&
           setC10(k10) && setC5(k5) && setC2(k2) && setC1(k1);
}

void Money::Read() {
    int v[15];
    cout << "Введіть кількість 9 номіналів купюр (від 500 до 1) та 6 номіналів монет (від 50 до 1 копійки):\n";
    do {
        for(int i = 0; i < 15; i++) cin >> v[i];
        if(!Init(v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8],v[9],v[10],v[11],v[12],v[13],v[14])) {
            cout << "Помилка. Всі значення мають бути >= 0. Повторіть ввід 15 чисел:\n";
        } else break;
    } while(true);
}

long long Money::TotalKopecks() const {
    return b500*50000LL + b200*20000LL + b100*10000LL + b50*5000LL + b20*2000LL +
           b10*1000LL + b5*500LL + b2*200LL + b1*100LL + c50*50LL + c25*25LL +
           c10*10LL + c5*5LL + c2*2LL + c1*1LL;
}

void Money::SetFromKopecks(long long kop) {
    b500 = kop / 50000; kop %= 50000; b200 = kop / 20000; kop %= 20000;
    b100 = kop / 10000; kop %= 10000; b50 = kop / 5000; kop %= 5000;
    b20 = kop / 2000; kop %= 2000; b10 = kop / 1000; kop %= 1000;
    b5 = kop / 500; kop %= 500; b2 = kop / 200; kop %= 200;
    b1 = kop / 100; kop %= 100; c50 = kop / 50; kop %= 50;
    c25 = kop / 25; kop %= 25; c10 = kop / 10; kop %= 10;
    c5 = kop / 5; kop %= 5; c2 = kop / 2; kop %= 2; c1 = kop;
}

string Money::toString() const {
    long long tk = TotalKopecks();
    long long uah = tk / 100;
    long long kop = tk % 100;
    string sKop = (kop < 10) ? "0" + to_string(kop) : to_string(kop);
    return to_string(uah) + "," + sKop;
}

void Money::Display() const { cout << toString() << " грн\n"; }

Money Money::Add(const Money& other) const {
    Money res; res.SetFromKopecks(TotalKopecks() + other.TotalKopecks()); return res;
}
Money Money::Sub(const Money& other) const {
    Money res; 
    long long diff = TotalKopecks() - other.TotalKopecks();
    res.SetFromKopecks(diff < 0 ? 0 : diff); return res;
}
double Money::Div(const Money& other) const {
    if (other.TotalKopecks() == 0) return 0; 
    return (double)TotalKopecks() / other.TotalKopecks();
}
Money Money::DivNum(double n) const {
    Money res; res.SetFromKopecks(TotalKopecks() / n); return res;
}
Money Money::MulNum(double n) const {
    Money res; res.SetFromKopecks(TotalKopecks() * n); return res;
}

bool Money::IsEqual(const Money& other) const { return TotalKopecks() == other.TotalKopecks(); }
bool Money::IsGreater(const Money& other) const { return TotalKopecks() > other.TotalKopecks(); }
bool Money::IsLess(const Money& other) const { return TotalKopecks() < other.TotalKopecks(); }