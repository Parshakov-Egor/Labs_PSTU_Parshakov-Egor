#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

typedef double (*FuncPtr)(double);

const double EPSILON = 0.0001;
const double REFERENCE_ROOT = 0.5629;
const int MAX_ITERATIONS = 1000;

struct MethodResult
{
    double root;
    int iterations;
};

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

MethodResult bisection(FuncPtr function, double a, double b, double epsilon)
{
    double fa = function(a);
    int k = 0;
    cout << "\nМетод половинного деления\n";
    cout << "k\ta_k\t\tb_k\t\tc_k\t\tF(c_k)\t\t|b_k-a_k|\n";
    while (fabs(b - a) > 2.0 * epsilon && k < MAX_ITERATIONS)
    {
        const double c = (a + b) / 2.0;
        const double fc = function(c);
        ++k;
        cout << k << '\t' << a << '\t' << b << '\t' << c << '\t'
             << fc << '\t' << fabs(b - a) << '\n';
        if (fa * fc < 0.0)
            b = c;
        else
        {
            a = c;
            fa = fc;
        }
    }
    const double root = (a + b) / 2.0;
    return {root, k};
}

MethodResult newton(FuncPtr function, FuncPtr functionDerivative,
                    double initial, double epsilon)
{
    double current = initial;
    int k = 0;
    cout << "\nМетод Ньютона\n";
    cout << "k\tx_k\t\tF(x_k)\t\tF'(x_k)\t\tx_(k+1)\t\t|dx|\n";
    while (k < MAX_ITERATIONS)
    {
        const double fx = function(current);
        const double dfx = functionDerivative(current);
        if (fabs(dfx) < 1e-14)
            return {current, k};
        const double next = current - fx / dfx;
        cout << k << '\t' << current << '\t' << fx << '\t' << dfx << '\t'
             << next << '\t' << fabs(next - current) << '\n';
        ++k;
        if (fabs(next - current) <= epsilon)
        {
            current = next;
            return {current, k};
        }
        current = next;
    }
    return {current, k};
}

MethodResult fixedPoint(FuncPtr phi, double initial, double epsilon)
{
    double current = initial;
    int k = 0;
    cout << "\nМетод простых итераций\n";
    cout << "k\tx_k\t\tphi(x_k)\t|x_(k+1)-x_k|\n";
    while (k < MAX_ITERATIONS)
    {
        const double next = phi(current);
        cout << k << '\t' << current << '\t' << next << '\t'
             << fabs(next - current) << '\n';
        ++k;
        if (fabs(next - current) <= epsilon)
        {
            current = next;
            return {current, k};
        }
        current = next;
    }
    return {current, k};
}

void printResult(const string& method, const MethodResult& result)
{
    cout << "\n" << method << '\n';
    cout << "Корень: " << result.root << '\n';
    cout << "Эталонный корень: " << REFERENCE_ROOT << '\n';
    cout << "Абсолютная ошибка: " << fabs(result.root - REFERENCE_ROOT) << '\n';
    cout << "Невязка |F(x)|: " << fabs(equation(result.root)) << '\n';
    cout << "Количество итераций: " << result.iterations << '\n';
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    cout << fixed << setprecision(10);
    cout << "Нелинейные уравнения. Вариант 16\n";
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0\n";
    cout << "Отрезок [0; 1], epsilon = " << EPSILON << '\n';
    cout << "F(0) = " << equation(0.0) << ", F(1) = " << equation(1.0) << '\n';
    cout << "F(0.8) * F''(0.8) = " << equation(0.8) * secondDerivative(0.8) << '\n';
    cout << "1 — половинное деление; 2 — Ньютон; 3 — простые итерации; 4 — все методы; 0 — выход\n";
    cout << "Выберите действие: ";

    int choice;
    cin >> choice;
    if (!cin || choice == 0)
        return 0;

    if (choice == 4)
    {
        const MethodResult bisectionResult = bisection(equation, 0.0, 1.0, EPSILON);
        const MethodResult newtonResult = newton(equation, derivative, 0.8, EPSILON);
        const MethodResult fixedPointResult = fixedPoint(iterationFunction, 0.5, EPSILON);
        cout << "\nИтоговое сравнение\n";
        printResult("Метод половинного деления", bisectionResult);
        printResult("Метод Ньютона", newtonResult);
        printResult("Метод простых итераций", fixedPointResult);
        return 0;
    }
    if (choice == 1)
    {
        const MethodResult result = bisection(equation, 0.0, 1.0, EPSILON);
        printResult("Метод половинного деления", result);
    }
    else if (choice == 2)
    {
        const MethodResult result = newton(equation, derivative, 0.8, EPSILON);
        printResult("Метод Ньютона", result);
    }
    else if (choice == 3)
    {
        const MethodResult result = fixedPoint(iterationFunction, 0.5, EPSILON);
        printResult("Метод простых итераций", result);
    }
    return 0;
}
