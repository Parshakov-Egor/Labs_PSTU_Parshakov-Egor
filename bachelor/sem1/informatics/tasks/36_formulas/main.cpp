#include <clocale>
#include <iomanip>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");

    // Одни и те же вычисления выполняются с разной точностью представления.
    const float a = 1000.0f;
    const float b = 0.0001f;
    const float numerator = (a + b) * (a + b) * (a + b)
                            - (a * a * a + 3.0f * a * a * b);
    const float denominator = 3.0f * a * b * b + b * b * b;
    const float resultFloat = numerator / denominator;

    const double aDouble = 1000.0;
    const double bDouble = 0.0001;
    const double numeratorDouble = (aDouble + bDouble) * (aDouble + bDouble) * (aDouble + bDouble)
                                   - (aDouble * aDouble * aDouble
                                      + 3.0 * aDouble * aDouble * bDouble);
    const double denominatorDouble = 3.0 * aDouble * bDouble * bDouble
                                     + bDouble * bDouble * bDouble;
    const double resultDouble = numeratorDouble / denominatorDouble;

    cout << scientific << setprecision(10);
    cout << "Вычисление ((a+b)^3-(a^3+3a^2b))/(3ab^2+b^3)\n";
    cout << "a = 1000, b = 0.0001\n";
    cout << "Тип float:  " << resultFloat << '\n';
    cout << "Тип double: " << resultDouble << '\n';
    cout << "Математически выражение равно 1; различие показывает влияние округления.\n";
    return 0;
}
