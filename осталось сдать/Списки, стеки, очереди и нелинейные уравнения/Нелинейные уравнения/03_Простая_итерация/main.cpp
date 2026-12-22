// Метод простой итерации: исходное уравнение преобразовано к виду x = phi(x).
// Программа выполняет три запуска с разными начальными приближениями.
// В консоли строятся графики y = phi(x), y = x и печатаются все итерации.

#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

const double EPSILON = 0.0001;
const double REFERENCE_ROOT = 0.5629;

// Исходная функция сохранена для независимой проверки полученного корня.
double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

// Итерационная функция: x(k+1) = phi(x(k)).
double phi(double x)
{
    return cos(sqrt(1.0 - 0.3 * x * x * x));
}

// Рисуем обе линии на квадратной области [0.3; 0.8] x [0.3; 0.8].
// P — точки y=phi(x), D — прямая y=x, R — их пересечение (корень).
void drawGraph()
{
    const int WIDTH = 51;
    const int HEIGHT = 21;
    char field[HEIGHT][WIDTH];
    for (int row = 0; row < HEIGHT; ++row)
        for (int column = 0; column < WIDTH; ++column)
            field[row][column] = ' ';

    for (int column = 0; column < WIDTH; ++column)
    {
        double x = 0.3 + 0.5 * column / 50.0;
        int rowPhi = 20 - static_cast<int>(round((phi(x) - 0.3) * 40.0));
        int rowLine = 20 - static_cast<int>(round((x - 0.3) * 40.0));
        if (rowPhi >= 0 && rowPhi < HEIGHT)
            field[rowPhi][column] = 'P';
        if (rowLine >= 0 && rowLine < HEIGHT)
            field[rowLine][column] = 'D';
    }
    int rootColumn = static_cast<int>(round((REFERENCE_ROOT - 0.3) * 100.0));
    int rootRow = 20 - static_cast<int>(round((REFERENCE_ROOT - 0.3) * 40.0));
    field[rootRow][rootColumn] = 'R';

    cout << "\nГеометрический смысл: переходим от прямой y=x к кривой y=phi(x),\n";
    cout << "затем обратно к прямой. Получается лестница, сходящаяся к R.\n";
    cout << "P — y=phi(x), D — y=x, R — неподвижная точка (корень).\n";
    for (int row = 0; row < HEIGHT; ++row)
    {
        for (int column = 0; column < WIDTH; ++column)
            cout << field[row][column];
        cout << endl;
    }
    cout << "x: 0.3" << string(43, ' ') << "0.8\n";
}

// Один запуск метода. Столбец phi(x) показывает вертикальный переход лестницы,
// а столбец «новое x» — возвращение на прямую y=x.
double fixedPointIteration(double initial, int& iterations)
{
    double current = initial;
    iterations = 0;
    cout << fixed << setprecision(9);
    cout << "Шаг |   текущее x   |     phi(x)    |    новое x    |  |разница|\n";
    cout << "----+---------------+---------------+---------------+-------------\n";

    while (iterations < 10000)
    {
        double next = phi(current);
        double difference = abs(next - current);
        ++iterations;
        cout << setw(3) << iterations << " | " << setw(13) << current
             << " | " << setw(13) << next << " | " << setw(13) << next
             << " | " << difference << endl;
        if (difference <= EPSILON)
            return next;
        current = next;
    }
    return current;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "МЕТОД ПРОСТОЙ ИТЕРАЦИИ. ВАРИАНТ 16\n";
    cout << "x = cos(sqrt(1 - 0.3x^3))\n";
    cout << "Формула: x(k+1) = phi(x(k))\n";
    cout << "Точность epsilon = " << EPSILON << "\n";
    drawGraph();

    double starts[3] = {0.5, 0.3, 0.8};
    double roots[3];
    for (int test = 0; test < 3; ++test)
    {
        cout << "\n\n========== ПОИСК КОРНЯ № " << test + 1 << " ==========\n";
        cout << "Начальное приближение x0 = " << starts[test] << endl;
        int iterations = 0;
        roots[test] = fixedPointIteration(starts[test], iterations);
        cout << fixed << setprecision(10);
        cout << "\nНайденный корень № " << test + 1 << ": " << roots[test] << endl;
        cout << "Итераций: " << iterations << endl;
        cout << "Проверка исходного уравнения F(корня): " << equation(roots[test]) << endl;
        cout << "Проверка phi(корня) - корень: " << phi(roots[test]) - roots[test] << endl;
        cout << "Абсолютная ошибка относительно 0.5629: "
             << abs(roots[test] - REFERENCE_ROOT) << endl;
    }

    cout << "\n\nСВОДКА: три найденных корня\n";
    for (int test = 0; test < 3; ++test)
        cout << test + 1 << ") x = " << roots[test]
             << ", округлённо: " << setprecision(4) << roots[test] << setprecision(10) << endl;
    return 0;
}
