#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

// Уравнение варианта 16 на отрезке [0; 1].
double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

// Указатель на функцию позволяет использовать решатель с другими уравнениями.
double bisection(double (*function)(double), double left, double right,
                 double epsilon, int& iterations)
{
    if (function == nullptr || left >= right || epsilon <= 0.0)
        throw invalid_argument("Некорректные параметры метода половинного деления.");

    double leftValue = function(left);
    double rightValue = function(right);
    if (leftValue * rightValue > 0.0)
        throw invalid_argument("Функция должна менять знак на концах отрезка.");

    const int maxIterations = 10000;
    for (int number = 1; number <= maxIterations; ++number)
    {
        double middle = (left + right) / 2.0;
        double middleValue = function(middle);
        iterations = number;
        if ((right - left) / 2.0 <= epsilon)
            return middle;
        if (leftValue * middleValue <= 0.0)
        {
            right = middle;
            rightValue = middleValue;
        }
        else
        {
            left = middle;
            leftValue = middleValue;
        }
    }
    throw runtime_error("Метод половинного деления не достиг заданной точности.");
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Метод половинного деления. Вариант 16." << endl;
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0, отрезок [0; 1]." << endl;

    const double epsilon = 0.0001;
    const double referenceRoot = 0.5629;
    int iterations = 0;
    double root = bisection(equation, 0.0, 1.0, epsilon, iterations);

    cout << fixed << setprecision(10);
    cout << "Корень: " << root << endl;
    cout << "Эталонный корень: " << setprecision(4) << referenceRoot << endl;
    cout << scientific << setprecision(6);
    cout << "Абсолютная ошибка: " << abs(root - referenceRoot) << endl;
    cout << "Итераций: " << iterations << endl;
    return 0;
}
