#pragma once
#include <string>

class Money {
private:
    int b500, b200, b100, b50, b20, b10, b5, b2, b1;
    int c50, c25, c10, c5, c2, c1;

public:
    Money();

    int getB500() const { return b500; } int getB200() const { return b200; }
    int getB100() const { return b100; } int getB50() const { return b50; }
    int getB20() const { return b20; }   int getB10() const { return b10; }
    int getB5() const { return b5; }     int getB2() const { return b2; }
    int getB1() const { return b1; }     int getC50() const { return c50; }
    int getC25() const { return c25; }   int getC10() const { return c10; }
    int getC5() const { return c5; }     int getC2() const { return c2; }
    int getC1() const { return c1; }

    bool setB500(int v); bool setB200(int v); bool setB100(int v);
    bool setB50(int v);  bool setB20(int v);  bool setB10(int v);
    bool setB5(int v);   bool setB2(int v);   bool setB1(int v);
    bool setC50(int v);  bool setC25(int v);  bool setC10(int v);
    bool setC5(int v);   bool setC2(int v);   bool setC1(int v);

    bool Init(int n500=0, int n200=0, int n100=0, int n50=0, int n20=0, int n10=0, int n5=0, int n2=0, int n1=0,
              int k50=0, int k25=0, int k10=0, int k5=0, int k2=0, int k1=0);
    
    void Read();
    void Display() const;
    std::string toString() const;

    long long TotalKopecks() const;
    void SetFromKopecks(long long kop);

    Money Add(const Money& other) const;
    Money Sub(const Money& other) const;
    double Div(const Money& other) const;
    Money DivNum(double n) const;
    Money MulNum(double n) const;

    bool IsEqual(const Money& other) const;
    bool IsGreater(const Money& other) const;
    bool IsLess(const Money& other) const;
};