#include <clocale>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    int a = 12;
    int* pointer = &a;
    int copy = *pointer;  // Копия хранит прежнее значение независимо от a.

    cout << "Исходные значения: a = " << a << ", copy = " << copy << endl;
    ++(*pointer);         // Разыменование позволяет изменить исходную переменную.
    cout << "После ++(*pointer): a = " << a << ", copy = " << copy << endl;
    cout << "Итог: " << a << " " << copy << endl;

    return 0;
}
