#include <iostream>
#include "../KwadratLib/Kwadrat.h" 

int main()
{
    Kwadrat k1, k2;

    std::cout << "Wpisuj dane w formacie: x y a (np. 0 0 5)" << std::endl;

    // (true/false)
    std::cout << std::boolalpha;

    std::cout << "--------------------------------\n";
    std::cout << "Podaj parametry kwadratu k1 (x y a): ";
    std::cin >> k1;

    std::cout << "Podaj parametry kwadratu k2 (x y a): ";
    std::cin >> k2;

    std::cout << "\nWczytano:\n";
    std::cout << "k1 = " << k1 << "\n";
    std::cout << "k2 = " << k2 << "\n\n";

    // 1. operacje na 2 kwadratach
    std::cout << "[ Arytmetyka Kwadrat + Kwadrat ]\n";
    std::cout << "k1 + k2 = " << (k1 + k2) << "\n";
    std::cout << "k1 - k2 = " << (k1 - k2) << "\n\n";

    // 2. operatory
    std::cout << "[ Porownania ]\n";
    std::cout << "k1 == k2 : " << (k1 == k2) << "\n";
    std::cout << "k1 != k2 : " << (k1 != k2) << "\n";
    std::cout << "k1 >  k2 : " << (k1 > k2) << "\n";
    std::cout << "k1 <  k2 : " << (k1 < k2) << "\n";
    std::cout << "k1 >= k2 : " << (k1 >= k2) << "\n";
    std::cout << "k1 <= k2 : " << (k1 <= k2) << "\n\n";

    // 3. metody 
    std::cout << "[ Metody ]\n";
    std::cout << "Pole k1 = " << k1.pole() << ", Obwod k1 = " << k1.obwod() << "\n";
    std::cout << "Pole k2 = " << k2.pole() << ", Obwod k2 = " << k2.obwod() << "\n";
    std::cout << "Czy k1 przecina k2? " << k1.przecina(k2) << "\n\n";

    // 4. operacje z punktem
    Punkt p{2.0, 2.0};
    std::cout << "[ Operacje z Punktem p(2.0, 2.0) na k1 ]\n";
    std::cout << "Czy k1 zawiera punkt p? " << k1.zawiera(p) << "\n";
    std::cout << "k1 + p = " << (k1 + p) << "\n";
    
    Kwadrat k3 = k1;
    k3 += p;
    std::cout << "k3 (kopia k1) += p = " << k3 << "\n\n";

    // 5. mnozenie
    double skalar = 2.0;
    std::cout << "[ Operacje ze skalarem k=" << skalar << " na k2 ]\n";
    std::cout << "k2 * 2.0 = " << (k2 * skalar) << "\n";
    
    Kwadrat k4 = k2;
    k4 /= skalar;
    std::cout << "k4(kopia k2) /= 2.0 = " << k4 << "\n";
    std::cout << "--------------------------------\n\n";
    

    return 0;
}