#include <clocale>
#include <iostream>
#include <vector>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n;
    cout << "Обнуление элементов одновременно выше двух диагоналей\n";
    cout << "Введите размер квадратной матрицы от 2 до 50: ";
    cin >> n;
    if (!cin || n < 2 || n > 50)
    {
        cout << "Ошибка: размер должен быть целым числом от 2 до 50.\n";
        return 0;
    }

    // Главная диагональ задаётся i == j, побочная — i + j == n - 1.
    // Условие i < j означает выше главной, а i + j < n - 1 — выше побочной.
    vector<vector<int>> matrix(n, vector<int>(n, 1));
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (i < j && i + j < n - 1)
                matrix[i][j] = 0;
        }
    }

    cout << "Главная диагональ: i == j\n";
    cout << "Побочная диагональ: i + j == n - 1\n";
    cout << "Готовая матрица:\n";
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
            cout << matrix[i][j] << ' ';
        cout << '\n';
    }
    return 0;
}
