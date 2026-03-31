#pragma once
#include "money.h"
#include <string>

class Bankomat {
private:
    std::string id;
    Money currentMoney;
    double minWithdraw;
    double maxWithdraw;

public:
    std::string getId() const { return id; }
    Money getCurrentMoney() const { return currentMoney; }
    double getMinWithdraw() const { return minWithdraw; }
    double getMaxWithdraw() const { return maxWithdraw; }

    bool setId(std::string v);
    bool setMinWithdraw(double v);
    bool setMaxWithdraw(double v);
    bool setCurrentMoney(Money m);

    bool Init(std::string i, double minW, double maxW, Money startMoney);
    void Read();
    void Display() const;
    std::string toString() const;

    void LoadMoney(const Money& m);
    bool WithdrawMoney(double amount);
};