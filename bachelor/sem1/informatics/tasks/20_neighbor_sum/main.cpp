// Задание «Сумма».
// Найти первый чётный элемент массива. Если он находится внутри массива,
// заменить его суммой двух соседей; первый или последний элемент заменить нулём.

#include <clocale>
#include <iostream>
#include <new>

using namespace std;

void printArray(const int* values, int size, const char* title)
{
    cout << title;
    for (int i = 0; i < size; ++i)
        cout << values[i] << (i + 1 == size ? '\n' : ' ');
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Задание «Сумма»: замена первого чётного элемента." << endl;

    int n;
    cout << "Введите размер массива: ";
    cin >> n;
    if (!cin || n < 1)
    {
        cout << "Ошибка: размер должен быть положительным целым числом." << endl;
        return 1;
    }

    int* values = new (nothrow) int[n];
    if (values == nullptr)
    {
        cout << "Ошибка: недостаточно памяти для массива." << endl;
        return 1;
    }

    cout << "Введите " << n << " целых чисел через пробел:" << endl;
    for (int i = 0; i < n; ++i)
    {
        cin >> values[i];
        if (!cin)
        {
            cout << "Ошибка: элемент № " << i + 1 << " не является целым числом." << endl;
            delete[] values;
            return 1;
        }
    }
    printArray(values, n, "Исходный массив: ");

    int evenIndex = -1;
    for (int i = 0; i < n; ++i)
    {
        cout << "Проверка a[" << i << "] = " << values[i] << ": "
             << (values[i] % 2 == 0 ? "чётное" : "нечётное") << "." << endl;
        if (values[i] % 2 == 0)
        {
            evenIndex = i;
            break;  // По условию обрабатывается только первый чётный элемент.
        }
    }

    if (evenIndex == -1)
    {
        cout << "Чётных элементов нет. Массив остаётся без изменений." << endl;
    }
    else if (evenIndex == 0 || evenIndex == n - 1)
    {
        cout << "Чётный элемент находится на границе, поэтому двух соседей нет." << endl;
        values[evenIndex] = 0;
        cout << "Элементу a[" << evenIndex << "] присвоен ноль." << endl;
    }
    else
    {
        // Оба слагаемых берутся из исходных соседних ячеек.
        // Только один элемент меняется, поэтому дополнительная копия не нужна.
        int left = values[evenIndex - 1];
        int right = values[evenIndex + 1];
        values[evenIndex] = left + right;
        cout << "Соседи: " << left << " и " << right << "." << endl;
        cout << "Новое значение a[" << evenIndex << "] = " << left << " + "
             << right << " = " << values[evenIndex] << "." << endl;
    }

    printArray(values, n, "Результат: ");
    delete[] values;
    cout << "Память массива освобождена. Работа завершена." << endl;
    return 0;
}
