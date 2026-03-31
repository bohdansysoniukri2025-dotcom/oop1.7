#include "Bankomat.h"
#include <iostream>

using namespace std;

bool Bankomat::setId(string v) { if(v.empty()) return false; id = v; return true; }
bool Bankomat::setMinWithdraw(double v) { if(v <= 0) return false; minWithdraw = v; return true; }
bool Bankomat::setMaxWithdraw(double v) { if(v < minWithdraw) return false; maxWithdraw = v; return true; }
bool Bankomat::setCurrentMoney(Money m) { currentMoney = m; return true; }

bool Bankomat::Init(string i, double minW, double maxW, Money startMoney) {
    if(minW <= 0 || maxW < minW || i.empty()) return false;
    id = i; minWithdraw = minW; maxWithdraw = maxW; currentMoney = startMoney;
    return true;
}

void Bankomat::Read() {
    string i; double minW, maxW;
    do {
        cout << "Введіть ID банкомату: "; cin >> i;
        cout << "Мін. сума зняття: "; cin >> minW;
        cout << "Макс. сума зняття: "; cin >> maxW;
    } while (!Init(i, minW, maxW, Money())); 
    
    cout << "--- Завантаження початкових коштів у банкомат ---\n";
    currentMoney.Read(); 
}

void Bankomat::Display() const {
    cout << "Банкомат ID: " << id << "\nМін. зняття: " << minWithdraw << " Макс: " << maxWithdraw 
         << "\nЗалишок: " << toString() << " грн\n";
}

string Bankomat::toString() const {
    return currentMoney.toString();
}

void Bankomat::LoadMoney(const Money& m) {
    currentMoney = currentMoney.Add(m);
}

bool Bankomat::WithdrawMoney(double amount) {
    if (amount < minWithdraw || amount > maxWithdraw) {
        cout << "Помилка: Сума " << amount << " не входить в межі (" << minWithdraw << " - " << maxWithdraw <<").\n";
        return false;
    }
    
    long long kopecksToWithdraw = amount * 100;
    if (kopecksToWithdraw > currentMoney.TotalKopecks()) {
        cout << "Помилка: Недостатньо коштів у банкоматі.\n";
        return false;
    }

    Money withdrawAmount;
    withdrawAmount.SetFromKopecks(kopecksToWithdraw);
    currentMoney = currentMoney.Sub(withdrawAmount);
    cout << "Успішно знято: " << withdrawAmount.toString() << " грн\n";
    return true;
}