// Задание «Диагонали № 2».
// Заполнить квадратную матрицу последовательными числами, затем обнулить
// элементы главной и побочной диагоналей и вывести обе версии матрицы.

#include <clocale>
#include <iomanip>
#include <iostream>

using namespace std;

const int MAX_SIZE = 20;

void printMatrix(const int matrix[MAX_SIZE][MAX_SIZE], int n, const char* title)
{
    cout << "\n" << title << endl;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
            cout << setw(4) << matrix[i][j];
        cout << endl;
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Диагонали № 2: обнуление двух диагоналей матрицы." << endl;

    int n;
    cout << "Введите размер матрицы от 2 до 20: ";
    cin >> n;
    if (!cin || n < 2 || n > MAX_SIZE)
    {
        cout << "Ошибка: размер должен быть целым числом от 2 до 20." << endl;
        return 1;
    }

    int matrix[MAX_SIZE][MAX_SIZE]{};
    int value = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            matrix[i][j] = value++;
            cout << "Заполнена ячейка [" << i << "][" << j << "] числом "
                 << matrix[i][j] << "." << endl;
        }
    }
    printMatrix(matrix, n, "Исходная матрица:");

    int zeroCount = 0;
    for (int i = 0; i < n; ++i)
    {
        int mainColumn = i;          // Главная диагональ: i == j.
        int secondaryColumn = n - 1 - i; // Побочная: i + j == n - 1.

        if (matrix[i][mainColumn] != 0)
        {
            cout << "Главная диагональ: обнуляется [" << i << "]["
                 << mainColumn << "]." << endl;
            matrix[i][mainColumn] = 0;
            ++zeroCount;
        }
        if (matrix[i][secondaryColumn] != 0)
        {
            cout << "Побочная диагональ: обнуляется [" << i << "]["
                 << secondaryColumn << "]." << endl;
            matrix[i][secondaryColumn] = 0;
            ++zeroCount;
        }
        else
        {
            // В матрице нечётного размера центральный элемент принадлежит
            // обеим диагоналям и не должен быть посчитан дважды.
            cout << "Центральная ячейка [" << i << "][" << secondaryColumn
                 << "] уже обнулена при проходе главной диагонали." << endl;
        }
    }

    printMatrix(matrix, n, "Матрица после обнуления диагоналей:");
    cout << "Обнулено различных элементов: " << zeroCount << "." << endl;
    cout << "Обработка матрицы завершена." << endl;
    return 0;
}
