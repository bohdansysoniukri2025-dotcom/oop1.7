#include <iostream>
#include "Bankomat.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "ukr");

    cout << "--- Демонстрація роботи класу Money ---\n";
    Money m1, m2;
    
    m1.Init(10, 5); 
    m2.Init(0, 0, 10, 0, 0, 0, 0, 0, 0, 2);
    
    cout << "m1 = " << m1.toString() << " грн\n";
    cout << "m2 = " << m2.toString() << " грн\n";
    
    Money m3 = m1.Add(m2);
    cout << "m1 + m2 = " << m3.toString() << " грн\n";
    cout << "m1 / 2 = " << m1.DivNum(2).toString() << " грн\n";
    cout << "m1 > m2 : " << (m1.IsGreater(m2) ? "Так" : "Ні") << "\n\n";

    cout << "--- Демонстрація роботи класу Bankomat ---\n";
    Bankomat bStatic;
    bStatic.Init("ATM-101", 100.0, 5000.0, m1);
    bStatic.Display();

    cout << "\n--- Завантаження грошей (LoadMoney) ---\n";
    bStatic.LoadMoney(m2); 
    cout << "Залишок після завантаження: " << bStatic.toString() << " грн\n\n";

    cout << "--- Зняття грошей (WithdrawMoney) ---\n";
    bStatic.WithdrawMoney(50.0);   
    bStatic.WithdrawMoney(6000.0); 
    bStatic.WithdrawMoney(1500.50); 
    
    cout << "\nФінальний стан банкомату:\n";
    bStatic.Display();

    return 0;
}