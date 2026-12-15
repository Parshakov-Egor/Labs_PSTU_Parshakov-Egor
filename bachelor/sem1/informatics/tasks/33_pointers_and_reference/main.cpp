#include <clocale>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    int a = 4;
    int b = 9;
    int* p = &a;
    int* q = p;
    int& reference = *p;  // reference закрепляется за a.

    cout << "Исходные значения: a = " << a << ", b = " << b << endl;
    p = &b;               // q и reference по-прежнему связаны с a.
    *q += *p;
    cout << "После *q += *p: a = " << a << ", b = " << b << endl;
    *p = reference - 3;
    cout << "После *p = reference - 3: a = " << a << ", b = " << b << endl;
    q = p;
    *q += reference;
    cout << "После *q += reference: a = " << a << ", b = " << b << endl;
    cout << "Итог: " << a << " " << b << " " << reference << endl;

    return 0;
}
