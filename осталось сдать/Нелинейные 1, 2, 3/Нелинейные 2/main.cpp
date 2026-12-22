#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

// Функция и её аналитическая производная для уравнения варианта 16.
double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

double derivative(double x)
{
    return -1.0 / sqrt(1.0 - x * x)
           + 0.45 * x * x / sqrt(1.0 - 0.3 * x * x * x);
}

// Начальная точка 0.8 удовлетворяет условию сходимости варианта 16.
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
        iterations = number;
        if (abs(next - current) <= epsilon)
            return next;
        current = next;
    }
    throw runtime_error("Метод Ньютона не сошёлся за 10000 шагов.");
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Метод Ньютона. Вариант 16." << endl;
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0, начальная точка x0 = 0.8." << endl;

    const double epsilon = 0.0001;
    const double referenceRoot = 0.5629;
    int iterations = 0;
    double root = newton(equation, derivative, 0.8, epsilon, iterations);

    cout << fixed << setprecision(10);
    cout << "Корень: " << root << endl;
    cout << "Эталонный корень: " << setprecision(4) << referenceRoot << endl;
    cout << scientific << setprecision(6);
    cout << "Абсолютная ошибка: " << abs(root - referenceRoot) << endl;
    cout << "Итераций: " << iterations << endl;
    return 0;
}
