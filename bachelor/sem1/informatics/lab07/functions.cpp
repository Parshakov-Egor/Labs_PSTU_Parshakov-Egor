#include <cstdarg>
#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

struct Student
{
    string lastName;
    int course;
    double rating;
};

// Значения по умолчанию позволяют создавать студента тремя способами.
Student makeStudent(string lastName = "Паршаков", int course = 1, double rating = 4.75)
{
    return { lastName, course, rating };
}

void printStudent(const Student& student, const string& callForm)
{
    cout << callForm << ": фамилия — " << student.lastName
         << ", курс — " << student.course
         << ", рейтинг — " << fixed << setprecision(2)
         << student.rating << endl;
}

// Обрабатываются параметры с номерами 1, 3, 5 и так далее.
double maximumAtOddPositions(int count, ...)
{
    if (count <= 0)
        throw invalid_argument("Список параметров не должен быть пустым.");

    va_list arguments;
    va_start(arguments, count);
    double maximum = 0.0;
    bool hasMaximum = false;

    for (int index = 0; index < count; ++index)
    {
        double value = va_arg(arguments, double);
        if (index % 2 == 0 && (!hasMaximum || value > maximum))
        {
            maximum = value;
            hasMaximum = true;
        }
    }

    va_end(arguments);
    return maximum;
}

int countNegative(const signed char values[], int size)
{
    int count = 0;
    for (int index = 0; index < size; ++index)
        if (values[index] < 0)
            ++count;
    return count;
}

int countNegative(const int values[], int size)
{
    int count = 0;
    for (int index = 0; index < size; ++index)
        if (values[index] < 0)
            ++count;
    return count;
}

int countNegative(const double values[], int size)
{
    int count = 0;
    for (int index = 0; index < size; ++index)
        if (values[index] < 0.0)
            ++count;
    return count;
}

template <typename T>
int countNegativeTemplate(const T values[], int size)
{
    int count = 0;
    for (int index = 0; index < size; ++index)
        if (values[index] < T{})
            ++count;
    return count;
}

double equation(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

double iterationFunction(double x)
{
    return cos(sqrt(1.0 - 0.3 * x * x * x));
}

// Указатель на функцию позволяет применять решатель к разным уравнениям.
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

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Лабораторная работа № 7. Функции в C++. Вариант 16." << endl;

    cout << "\nЗадание 1. Функция с параметрами по умолчанию." << endl;
    printStudent(makeStudent("Паршаков", 1, 4.75), "Все параметры указаны");
    printStudent(makeStudent(), "Все параметры опущены");
    printStudent(makeStudent("Иванов", 2), "Указаны только первые параметры");

    cout << "\nЗадание 2. Переменное число параметров." << endl;
    cout << "Максимум на нечётных позициях: "
         << maximumAtOddPositions(5, 4.0, 10.0, -3.0, 7.0, 8.0) << endl;
    cout << "Максимум в другом списке: "
         << maximumAtOddPositions(6, -5.0, 100.0, 2.0, 30.0, 1.0, 20.0) << endl;

    const signed char charValues[] = { -2, 0, 4, -7, 1, -3 };
    const int intValues[] = { -5, 0, 2, -1, 7, -9, 4 };
    const double doubleValues[] = { -1.5, 2.0, 0.0, -3.2, 4.5 };

    cout << "\nЗадание 3. Перегруженные функции." << endl;
    cout << "Отрицательных элементов: " << countNegative(charValues, 6)
         << " (signed char)" << endl;
    cout << "Отрицательных элементов: " << countNegative(intValues, 7)
         << " (int)" << endl;
    cout << "Отрицательных элементов: " << countNegative(doubleValues, 5)
         << " (double)" << endl;

    cout << "\nЗадание 4. Шаблон функции." << endl;
    cout << "Отрицательных элементов: " << countNegativeTemplate(charValues, 6)
         << " (signed char)" << endl;
    cout << "Отрицательных элементов: " << countNegativeTemplate(intValues, 7)
         << " (int)" << endl;
    cout << "Отрицательных элементов: " << countNegativeTemplate(doubleValues, 5)
         << " (double)" << endl;

    cout << "\nЗадание 5. Решение нелинейного уравнения." << endl;
    cout << "F(x) = arccos(x) - sqrt(1 - 0.3x^3) = 0, отрезок [0; 1]." << endl;
    const double epsilon = 0.0001;
    int iterations = 0;
    double root = fixedPointIteration(iterationFunction, 0.5, epsilon, iterations);

    cout << fixed << setprecision(10);
    cout << "Метод итераций." << endl;
    cout << "Найденный корень: " << root << endl;
    cout << "Проверка F(x): " << equation(root) << endl;
    cout << "Эталонный корень: " << setprecision(4) << 0.5629 << endl;
    cout << "Абсолютная ошибка: " << scientific << setprecision(6)
         << abs(root - 0.5629) << endl;
    cout << "Количество итераций: " << iterations << endl;

    return 0;
}
