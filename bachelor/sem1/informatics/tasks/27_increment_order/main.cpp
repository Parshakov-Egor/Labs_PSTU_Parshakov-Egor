// Сравнение постфиксного i++ и префиксного ++i в циклах for и while.
// Программа выводит значения до и после увеличения, чтобы был виден порядок
// выполнения операций, а не только итоговая последовательность чисел.

#include <clocale>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Префиксная и постфиксная формы операции инкремента." << endl;

    cout << "\n1. Отдельное выражение i++:" << endl;
    int value = 5;
    int oldValue = value++;
    cout << "Исходное value = 5; oldValue = value++." << endl;
    cout << "oldValue = " << oldValue << " (старое значение), value = "
         << value << " (уже увеличено)." << endl;

    cout << "\n2. Отдельное выражение ++i:" << endl;
    value = 5;
    int newValue = ++value;
    cout << "Исходное value = 5; newValue = ++value." << endl;
    cout << "newValue = " << newValue << " и value = " << value
         << ": сначала выполнено увеличение, затем возвращено значение." << endl;

    cout << "\n3. Цикл for с i++ в условии:" << endl;
    for (int i = 1; i++ <= 2; )
    {
        // В теле цикла i уже увеличено, хотя сравнение использовало старое i.
        cout << "В теле цикла i = " << i << "." << endl;
    }

    cout << "\n4. Цикл for с ++i в условии:" << endl;
    for (int i = 1; ++i <= 2; )
    {
        // Здесь сравнивается уже увеличенное значение i.
        cout << "В теле цикла i = " << i << "." << endl;
    }

    cout << "\n5. while: печать i++:" << endl;
    int i = 1;
    while (i <= 3)
    {
        cout << "Напечатано " << i;
        ++i;
        cout << ", следующее i = " << i << "." << endl;
    }

    cout << "\n6. while: печать ++i:" << endl;
    i = 1;
    while (i <= 3)
    {
        ++i;
        cout << "Перед печатью i было увеличено, напечатано " << i << "." << endl;
    }

    cout << "\nВывод: в одиночной инструкции i++; и ++i; дают одинаковый итог," << endl;
    cout << "но внутри другого выражения возвращаемые значения различаются." << endl;
    return 0;
}
