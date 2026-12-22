// Метод половинного деления.
// Одну и ту же задачу решаем с тремя разными начальными отрезками.
// Для каждого запуска программа печатает все итерации и проверяет ответ.
// График функции и выбранный отрезок показываются символами прямо в консоли.

#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

const double EPSILON = 0.0001;
const double REFERENCE_ROOT = 0.5629;

// Исходная функция. Корень — это точка пересечения графика с осью Ox.
double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

// Рисуем приближённый график на сетке 61 x 21.
// A и B обозначают концы отрезка, R — примерное положение корня.
void drawGraph(double left, double right)
{
    const int WIDTH = 61;
    const int HEIGHT = 21;
    char field[HEIGHT][WIDTH];
    for (int row = 0; row < HEIGHT; ++row)
        for (int column = 0; column < WIDTH; ++column)
            field[row][column] = ' ';

    // Нулевая строка соответствует оси Ox: F(x) = 0.
    int zeroRow = 6;
    for (int column = 0; column < WIDTH; ++column)
        field[zeroRow][column] = '-';

    for (int column = 0; column < WIDTH; ++column)
    {
        double x = column / 60.0;
        double y = equation(x);
        int row = zeroRow - static_cast<int>(round(y * 10.0));
        if (row >= 0 && row < HEIGHT)
            field[row][column] = '*';
    }

    int a = static_cast<int>(round(left * 60.0));
    int b = static_cast<int>(round(right * 60.0));
    int r = static_cast<int>(round(REFERENCE_ROOT * 60.0));
    field[zeroRow][a] = 'A';
    field[zeroRow][b] = 'B';
    field[zeroRow][r] = 'R';

    cout << "\nГеометрический смысл: корень лежит между A и B.\n";
    cout << "* — график F(x), --- — ось Ox, R — корень.\n";
    for (int row = 0; row < HEIGHT; ++row)
    {
        for (int column = 0; column < WIDTH; ++column)
            cout << field[row][column];
        cout << endl;
    }
    cout << "x: 0" << string(56, ' ') << "1\n";
}

// Один запуск метода. На каждом шаге середина отрезка становится новой границей.
double bisection(double left, double right, int& iterations)
{
    cout << fixed << setprecision(7);
    cout << "Шаг |       a       |       b       |    середина   |  F(середины)  | новый отрезок\n";
    cout << "----+---------------+---------------+---------------+---------------+------------------\n";

    iterations = 0;
    while ((right - left) / 2.0 > EPSILON / 2.0 && iterations < 10000)
    {
        double middle = (left + right) / 2.0;
        double middleValue = equation(middle);
        ++iterations;

        cout << setw(3) << iterations << " | " << setw(13) << left
             << " | " << setw(13) << right << " | " << setw(13) << middle
             << " | " << setw(13) << middleValue << " | ";

        // Знак произведения показывает, в какой половине остался корень.
        if (equation(left) * middleValue <= 0.0)
            right = middle;
        else
            left = middle;
        cout << "[" << left << "; " << right << "]\n";
    }
    return (left + right) / 2.0;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "МЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ. ВАРИАНТ 16\n";
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0\n";
    cout << "Точность epsilon = " << EPSILON << "\n";

    // Все три отрезка содержат корень, но имеют разные границы.
    double intervals[3][2] = {{0.0, 1.0}, {0.4, 0.8}, {0.5, 0.6}};
    double roots[3];

    for (int test = 0; test < 3; ++test)
    {
        double a = intervals[test][0];
        double b = intervals[test][1];
        cout << "\n\n========== ПОИСК КОРНЯ № " << test + 1 << " ==========\n";
        cout << "Начальный отрезок: [" << a << "; " << b << "]\n";
        cout << "F(a) = " << equation(a) << ", F(b) = " << equation(b) << endl;
        cout << "Знаки разные, следовательно, внутри есть корень.\n";
        drawGraph(a, b);

        int iterations = 0;
        roots[test] = bisection(a, b, iterations);
        cout << fixed << setprecision(10);
        cout << "\nНайденный корень № " << test + 1 << ": " << roots[test] << endl;
        cout << "Итераций: " << iterations << endl;
        cout << "Проверка F(корня): " << equation(roots[test]) << endl;
        cout << "Абсолютная ошибка относительно 0.5629: "
             << abs(roots[test] - REFERENCE_ROOT) << endl;
    }

    cout << "\n\nСВОДКА: три найденных корня\n";
    for (int test = 0; test < 3; ++test)
        cout << test + 1 << ") x = " << roots[test]
             << ", округлённо: " << setprecision(4) << roots[test] << setprecision(10) << endl;
    return 0;
}
