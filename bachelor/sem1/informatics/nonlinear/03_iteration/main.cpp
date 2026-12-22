#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

// Исходное уравнение используется для проверки полученного корня.
double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

// Эквивалентная форма x = phi(x) обладает сходимостью на отрезке [0; 1].
double iterationFunction(double x)
{
    return cos(sqrt(1.0 - 0.3 * x * x * x));
}

double fixedPointIteration(double (*function)(double), double initial,
                           double epsilon, int& iterations)
{
    if (function == nullptr || epsilon <= 0.0)
        throw invalid_argument("Некорректные параметры метода итераций.");

    const int maxIterations = 10000;
    double current = initial;
    for (int number = 1; number <= maxIterations; ++number)
    {
        double next = function(current);
        iterations = number;
        if (abs(next - current) <= epsilon)
            return next;
        current = next;
    }
    throw runtime_error("Метод итераций не сошёлся за 10000 шагов.");
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Метод простой итерации. Вариант 16." << endl;
    cout << "x = cos(sqrt(1 - 0.3x^3)), начальная точка x0 = 0.5." << endl;

    const double epsilon = 0.0001;
    const double referenceRoot = 0.5629;
    int iterations = 0;
    double root = fixedPointIteration(iterationFunction, 0.5, epsilon, iterations);

    cout << fixed << setprecision(10);
    cout << "Корень: " << root << endl;
    cout << "Проверка F(x): " << equation(root) << endl;
    cout << "Эталонный корень: " << setprecision(4) << referenceRoot << endl;
    cout << scientific << setprecision(6);
    cout << "Абсолютная ошибка: " << abs(root - referenceRoot) << endl;
    cout << "Итераций: " << iterations << endl;
    return 0;
}
