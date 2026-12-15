#include <clocale>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    int a = 5;
    int b = 8;
    int& first = a;
    int& second = a;
    int copy = a;         // Это самостоятельная переменная, а не ссылка.

    cout << "Исходные значения: a = " << a << ", b = " << b
         << ", copy = " << copy << endl;
    first = b;
    second += 2;          // Обе ссылки изменяют один и тот же объект a.
    b = copy;
    cout << "После изменений: a = " << a << ", b = " << b
         << ", copy = " << copy << endl;
    cout << "Итог: " << a << " " << b << " " << first << " "
         << second << " " << copy << endl;

    return 0;
}
