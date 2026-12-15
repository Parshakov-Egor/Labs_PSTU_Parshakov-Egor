#include <clocale>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    int a = 2;
    int b = 5;
    int c = 8;
    int* pointer = &a;
    int& reference = a;
    int copy = *pointer;

    cout << "Исходные значения: a = " << a << ", b = " << b
         << ", c = " << c << ", copy = " << copy << endl;
    *pointer = b;         // Меняется a.
    pointer = &c;
    reference = *pointer; // Значение c копируется в a.
    *pointer = b + copy;  // Меняется c.
    pointer = &b;
    *pointer = reference - copy;
    ++reference;          // В итоге увеличивается a.

    cout << "После всех операций: a = " << a << ", b = " << b
         << ", c = " << c << ", copy = " << copy << endl;
    cout << "Итог: " << a << " " << b << " " << c << " " << copy << endl;
    cout << "Конец указателя: pointer указывает на b, reference ссылается на a." << endl;

    return 0;
}
