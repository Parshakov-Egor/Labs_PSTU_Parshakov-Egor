// Проверка скобок через стек: открывающие скобки добавляются в стек,
// а каждая закрывающая должна соответствовать последней открывающей.

// Проверка правильности вложенности круглых, квадратных и фигурных скобок.
// Открывающая скобка помещается в стек. Закрывающая сравнивается с вершиной.
// Ошибка возникает при несовпадении пары, пустом стеке при закрытии или
// непустом стеке после просмотра всей строки.

#include <clocale>
#include <iostream>
#include <limits>
#include <stack>
#include <string>

using namespace std;

// Распознаём три вида открывающих скобок.
bool isOpening(char symbol)
{
    return symbol == '(' || symbol == '[' || symbol == '{';
}

// Распознаём три вида закрывающих скобок.
bool isClosing(char symbol)
{
    return symbol == ')' || symbol == ']' || symbol == '}';
}

// Проверяем, образуют ли две скобки правильную пару.
bool isPair(char opening, char closing)
{
    return (opening == '(' && closing == ')')
        || (opening == '[' && closing == ']')
        || (opening == '{' && closing == '}');
}

// Главный алгоритм: стек хранит ещё не закрытые скобки.
bool checkBrackets(const string& expression)
{
    stack<char> brackets;
    bool correct = true;

    cout << "\nПроверяется выражение: " << expression << endl;
    for (size_t i = 0; i < expression.size(); ++i)
    {
        char symbol = expression[i];
        if (isOpening(symbol))
        {
            brackets.push(symbol);
            cout << "Позиция " << i << ": открывающая '" << symbol
                 << "' добавлена в стек. Глубина: " << brackets.size() << "." << endl;
        }
        else if (isClosing(symbol))
        {
            cout << "Позиция " << i << ": найдена закрывающая '" << symbol << "'. ";
            if (brackets.empty())
            {
                cout << "Ошибка: стек пуст, открывающей пары нет." << endl;
                correct = false;
                break;
            }

            char opening = brackets.top();
            if (!isPair(opening, symbol))
            {
                cout << "Ошибка: вершина '" << opening
                     << "' не образует пару с '" << symbol << "'." << endl;
                correct = false;
                break;
            }

            brackets.pop();
            cout << "Пара '" << opening << symbol
                 << "' совпала, открывающая скобка снята со стека." << endl;
        }
        else
        {
            // Остальные символы не влияют на структуру скобок.
            cout << "Позиция " << i << ": символ '" << symbol
                 << "' не является скобкой и пропускается." << endl;
        }
    }

    if (correct && !brackets.empty())
    {
        cout << "Ошибка: после конца строки осталось незакрытых скобок: "
             << brackets.size() << "." << endl;
        correct = false;
    }
    if (correct)
        cout << "Результат: скобки расставлены правильно, стек пуст." << endl;
    else
        cout << "Результат: вложенность скобок нарушена." << endl;
    return correct;
}

// Читаем строки целиком и проверяем каждую отдельно.
int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Проверка вложенности скобок (), [] и {} с помощью стека." << endl;

    int testCount;
    cout << "Введите количество проверяемых строк: ";
    cin >> testCount;
    if (!cin || testCount < 1)
    {
        cout << "Ошибка: количество строк должно быть положительным." << endl;
        return 1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int correctCount = 0;
    for (int test = 1; test <= testCount; ++test)
    {
        cout << "\nВведите строку № " << test << ": ";
        string expression;
        getline(cin, expression);
        if (!cin)
        {
            cout << "Ошибка чтения строки." << endl;
            return 1;
        }
        if (checkBrackets(expression))
            ++correctCount;
    }

    cout << "\nПроверка завершена. Правильных строк: " << correctCount
         << " из " << testCount << "." << endl;
    return 0;
}
