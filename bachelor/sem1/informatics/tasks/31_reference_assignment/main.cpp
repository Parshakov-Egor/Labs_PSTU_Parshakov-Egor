#include <clocale>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    int a = 10;
    int b = 20;
    int& reference = a;  // Ссылка остаётся связанной именно с переменной a.

    cout << "Исходные значения: a = " << a << ", b = " << b << endl;
    reference = b;       // Значение b присваивается переменной a.
    cout << "После reference = b: a = " << a << ", b = " << b << endl;
    ++reference;         // Увеличивается a, а не сама ссылка и не b.
    cout << "После ++reference: a = " << a << ", b = " << b << endl;
    cout << "Итог: " << a << " " << b << endl;

    return 0;
}
