// Метод Ньютона: следующее приближение получается по касательной к графику.
// Выполняем три запуска с разными начальными точками x0.
// Все промежуточные приближения и проверки выводятся подробно в консоль.

#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

const double EPSILON = 0.0001;
const double REFERENCE_ROOT = 0.5629;

double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

// Производная нужна для построения касательной в текущей точке.
double derivative(double x)
{
    return -1.0 / sqrt(1.0 - x * x)
           + 0.45 * x * x / sqrt(1.0 - 0.3 * x * x * x);
}

// Символьный график: N показывает начальную точку, R — положение корня.
// Двойные двоеточия проводят вертикаль от начальной точки к оси Ox.
void drawGraph(double initial)
{
    const int WIDTH = 61;
    const int HEIGHT = 21;
    char field[HEIGHT][WIDTH];
    for (int row = 0; row < HEIGHT; ++row)
        for (int column = 0; column < WIDTH; ++column)
            field[row][column] = ' ';

    int zeroRow = 6;
    for (int column = 0; column < WIDTH; ++column)
        field[zeroRow][column] = '-';
    for (int column = 0; column < WIDTH; ++column)
    {
        double x = column / 60.0;
        int row = zeroRow - static_cast<int>(round(equation(x) * 10.0));
        if (row >= 0 && row < HEIGHT)
            field[row][column] = '*';
    }

    int startColumn = static_cast<int>(round(initial * 60.0));
    int startRow = zeroRow - static_cast<int>(round(equation(initial) * 10.0));
    for (int row = min(zeroRow, startRow); row <= max(zeroRow, startRow); ++row)
        field[row][startColumn] = ':';
    field[startRow][startColumn] = 'N';
    field[zeroRow][static_cast<int>(round(REFERENCE_ROOT * 60.0))] = 'R';

    cout << "\nГеометрический смысл: касательная в N пересекает ось Ox\n";
    cout << "в новой точке; повторяя это действие, приближаемся к R.\n";
    cout << "* — график F(x), N — начальная точка, R — корень.\n";
    for (int row = 0; row < HEIGHT; ++row)
    {
        for (int column = 0; column < WIDTH; ++column)
            cout << field[row][column];
        cout << endl;
    }
    cout << "x: 0" << string(56, ' ') << "1\n";
}

// Один запуск метода Ньютона с подробной таблицей приближений.
double newton(double initial, int& iterations)
{
    double current = initial;
    iterations = 0;
    cout << fixed << setprecision(8);
    cout << "Шаг |    старое x   |      F(x)     |     F'(x)     |    новое x    |  |разница|\n";
    cout << "----+---------------+---------------+---------------+---------------+-------------\n";

    while (iterations < 10000)
    {
        double value = equation(current);
        double slope = derivative(current);
        // Касательная: y = F(x) + F'(x)(X - x). При y=0 получаем формулу ниже.
        double next = current - value / slope;
        double difference = abs(next - current);
        ++iterations;
        cout << setw(3) << iterations << " | " << setw(13) << current
             << " | " << setw(13) << value << " | " << setw(13) << slope
             << " | " << setw(13) << next << " | " << difference << endl;
        if (difference <= EPSILON)
            return next;
        current = next;
    }
    return current;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "МЕТОД НЬЮТОНА. ВАРИАНТ 16\n";
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0\n";
    cout << "Формула: x(k+1) = x(k) - F(x(k)) / F'(x(k))\n";
    cout << "Точность epsilon = " << EPSILON << "\n";

    double starts[3] = {0.8, 0.7, 0.4};
    double roots[3];
    for (int test = 0; test < 3; ++test)
    {
        cout << "\n\n========== ПОИСК КОРНЯ № " << test + 1 << " ==========\n";
        cout << "Начальное приближение x0 = " << starts[test] << endl;
        drawGraph(starts[test]);
        int iterations = 0;
        roots[test] = newton(starts[test], iterations);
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
