#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

double derivative(double x)
{
    return -1.0 / sqrt(1.0 - x * x)
           + 0.45 * x * x / sqrt(1.0 - 0.3 * x * x * x);
}

double secondDerivative(double x)
{
    return -x / pow(1.0 - x * x, 1.5)
           + (0.9 * x - 0.0675 * pow(x, 4))
             / pow(1.0 - 0.3 * x * x * x, 1.5);
}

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
        if (abs(next - current) <= epsilon)
        {
            iterations = number;
            return next;
        }
        current = next;
    }
    throw runtime_error("Метод итераций не сошёлся за 10000 шагов.");
}

double bisection(double (*function)(double), double left, double right,
                 double epsilon, int& iterations)
{
    if (function == nullptr || left >= right || epsilon <= 0.0 ||
        function(left) * function(right) > 0.0)
        throw invalid_argument("На концах отрезка должны быть разные знаки функции.");

    const int maxIterations = 10000;
    iterations = 0;
    while ((right - left) / 2.0 > epsilon && iterations < maxIterations)
    {
        double middle = (left + right) / 2.0;
        if (function(left) * function(middle) <= 0.0)
            right = middle;
        else
            left = middle;
        ++iterations;
    }

    if ((right - left) / 2.0 > epsilon)
        throw runtime_error("Метод половинного деления не достиг заданной точности.");
    return (left + right) / 2.0;
}

double newton(double (*function)(double), double (*functionDerivative)(double),
              double initial, double epsilon, int& iterations)
{
    if (function == nullptr || functionDerivative == nullptr || epsilon <= 0.0)
        throw invalid_argument("Некорректные параметры метода Ньютона.");

    const int maxIterations = 10000;
    double current = initial;
    for (int number = 1; number <= maxIterations; ++number)
    {
        double slope = functionDerivative(current);
        if (abs(slope) < 1e-14)
            throw runtime_error("Производная слишком близка к нулю.");

        double next = current - function(current) / slope;
        if (abs(next - current) <= epsilon)
        {
            iterations = number;
            return next;
        }
        current = next;
    }
    throw runtime_error("Метод Ньютона не сошёлся за 10000 шагов.");
}

void printResult(const string& method, double root, int iterations)
{
    const double referenceRoot = 0.5629;
    cout << "\n" << method << endl;
    cout << fixed << setprecision(10);
    cout << "Корень: " << root << endl;
    cout << scientific << setprecision(6);
    cout << "Невязка F(x): " << equation(root) << endl;
    cout << "Абсолютная ошибка: " << abs(root - referenceRoot) << endl;
    cout << "Итераций: " << iterations << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Численные методы решения нелинейных уравнений. Вариант 16." << endl;
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0, отрезок [0; 1]." << endl;

    const double epsilon = 0.0001;
    cout << fixed << setprecision(6);
    cout << "Точность epsilon: " << epsilon << endl;
    cout << "Эталонное значение: " << setprecision(4) << 0.5629 << endl;
    cout << "F(0) = " << setprecision(10) << equation(0.0)
         << ", F(1) = " << equation(1.0) << endl;
    cout << "F(0.8) * F''(0.8) = "
         << equation(0.8) * secondDerivative(0.8) << " > 0" << endl;

    int iterationCount = 0;
    double root = fixedPointIteration(iterationFunction, 0.5, epsilon, iterationCount);
    printResult("Метод итераций", root, iterationCount);

    int bisectionCount = 0;
    root = bisection(equation, 0.0, 1.0, epsilon, bisectionCount);
    printResult("Метод половинного деления", root, bisectionCount);

    cout << "\nНачальное приближение x0 = 0.8 для метода Ньютона." << endl;
    int newtonCount = 0;
    root = newton(equation, derivative, 0.8, epsilon, newtonCount);
    printResult("Метод Ньютона", root, newtonCount);

    return 0;
}
