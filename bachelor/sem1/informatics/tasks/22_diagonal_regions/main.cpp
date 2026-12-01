// Обнуление областей матрицы относительно диагоналей.
// Строятся три результата: нули выше главной диагонали, нули выше побочной
// диагонали и нули в объединении этих областей. Исходная матрица сохраняется.

#include <clocale>
#include <iomanip>
#include <iostream>

using namespace std;

const int MAX_SIZE = 15;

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
    cout << "Сравнение областей выше главной и побочной диагоналей." << endl;

    int n;
    cout << "Введите размер квадратной матрицы (2–15): ";
    cin >> n;
    if (!cin || n < 2 || n > MAX_SIZE)
    {
        cout << "Ошибка: введено недопустимое значение размера." << endl;
        return 1;
    }

    int original[MAX_SIZE][MAX_SIZE]{};
    int aboveMain[MAX_SIZE][MAX_SIZE]{};
    int aboveSecondary[MAX_SIZE][MAX_SIZE]{};
    int combined[MAX_SIZE][MAX_SIZE]{};

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            original[i][j] = i * n + j + 1;

            // i < j означает, что столбец находится правее главной диагонали.
            bool mainCondition = i < j;
            // i + j < n - 1 выделяет клетки выше побочной диагонали.
            bool secondaryCondition = i + j < n - 1;

            aboveMain[i][j] = mainCondition ? 0 : original[i][j];
            aboveSecondary[i][j] = secondaryCondition ? 0 : original[i][j];
            combined[i][j] = (mainCondition || secondaryCondition) ? 0 : original[i][j];

            cout << "Ячейка [" << i << "][" << j << "]: выше главной — "
                 << (mainCondition ? "да" : "нет") << ", выше побочной — "
                 << (secondaryCondition ? "да" : "нет") << "." << endl;
        }
    }

    printMatrix(original, n, "Исходная матрица:");
    printMatrix(aboveMain, n, "Нули выше главной диагонали:");
    printMatrix(aboveSecondary, n, "Нули выше побочной диагонали:");
    printMatrix(combined, n, "Нули в объединении двух областей:");
    cout << "\nВсе три варианта построены из одной исходной матрицы." << endl;
    return 0;
}
