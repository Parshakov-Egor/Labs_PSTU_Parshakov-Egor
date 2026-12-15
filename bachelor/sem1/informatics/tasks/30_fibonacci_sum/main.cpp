#include <clocale>
#include <iostream>

using namespace std;

// Возвращает элемент последовательности с индексом n: F(0) = 0, F(1) = 1.
long long fibonacci(int n)
{
    long long previous = 0;
    long long current = 1;
    for (int index = 0; index < n; ++index)
    {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return previous;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int count;
    cout << "Введите количество чисел Фибоначчи (от 1 до 46): ";
    cin >> count;
    if (!cin || count < 1 || count > 46)
    {
        cout << "Ошибка: количество должно быть целым числом от 1 до 46." << endl;
        return 1;
    }

    long long sum = 0;
    cout << "Последовательность: ";
    for (int index = 0; index < count; ++index)
    {
        long long value = fibonacci(index);
        sum += value;
        cout << value << (index + 1 == count ? '\n' : ' ');
    }

    cout << "Сумма первых " << count << " чисел Фибоначчи: " << sum << endl;
    return 0;
}
