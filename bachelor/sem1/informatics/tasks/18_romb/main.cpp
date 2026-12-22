#include <clocale>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n;
    cout << "Ромб в квадратной матрице\n";
    cout << "Введите нечётный размер от 3 до 99: ";
    cin >> n;
    if (!cin || n < 3 || n > 99 || n % 2 == 0)
    {
        cout << "Ошибка: размер должен быть нечётным числом от 3 до 99.\n";
        return 0;
    }

    // Символы заранее заполняют всю матрицу, поэтому внешняя область остаётся пустой.
    vector<string> picture(n, string(n, ' '));
    const int center = n / 2;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            const int distance = abs(i - center) + abs(j - center);
            if (distance == center)
                picture[i][j] = '1';
            else if (distance < center)
                picture[i][j] = '0';
        }
    }

    cout << "Готовая матрица:\n";
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
            cout << picture[i][j] << ' ';
        cout << '\n';
    }
    cout << "1 — граница, 0 — внутренняя область, пробел — снаружи.\n";
    return 0;
}
