// Стек на односвязном списке работает по правилу LIFO:
// последний добавленный элемент извлекается первым.

#include <clocale>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

// Узел хранит значение и ссылку на следующий элемент стека.
struct Node
{
    int value;
    Node* next;
};

// top указывает на вершину, size — количество элементов.
struct Stack
{
    Node* top = nullptr;
    int size = 0;
};

// Новый узел становится вершиной и ссылается на старую вершину.
void push(Stack& stack, int value)
{
    stack.top = new Node{value, stack.top};
    ++stack.size;
}

// Снимаем верхний узел и освобождаем его память.
bool pop(Stack& stack, int& value)
{
    if (stack.top == nullptr)
        return false;
    Node* removed = stack.top;
    value = removed->value;
    stack.top = removed->next;
    delete removed;
    --stack.size;
    return true;
}

// Печать выполняется от вершины к основанию.
void printStack(const Stack& stack, const char* title)
{
    cout << title << " (" << stack.size << "): ";
    if (stack.top == nullptr)
        cout << "стек пуст";
    for (Node* current = stack.top; current != nullptr; current = current->next)
        cout << current->value << " ";
    cout << endl;
}

// Повторяем pop, пока стек не станет пустым.
void clear(Stack& stack)
{
    int ignored = 0;
    while (pop(stack, ignored))
    {
    }
}

// В файл элементы записываются от вершины к основанию.
bool saveToFile(const Stack& stack, const char* fileName)
{
    ofstream output(fileName);
    if (!output)
        return false;
    output << stack.size << '\n';
    for (Node* current = stack.top; current != nullptr; current = current->next)
        output << current->value << '\n';
    return static_cast<bool>(output);
}

// Читаем элементы в обратном порядке, чтобы восстановить вершину.
bool loadFromFile(Stack& stack, const char* fileName)
{
    ifstream input(fileName);
    int count;
    if (!input || !(input >> count) || count < 0)
        return false;

    vector<int> values;
    values.reserve(static_cast<size_t>(count));
    for (int index = 0; index < count; ++index)
    {
        int value;
        if (!(input >> value))
            return false;
        values.push_back(value);
    }

    clear(stack);
    for (int index = count - 1; index >= 0; --index)
        push(stack, values[static_cast<size_t>(index)]);
    return true;
}

// Демонстрация добавления, извлечения и работы с файлом.
int main()
{
    setlocale(LC_ALL, "Russian");
    Stack stack;
    const char* fileName = "stack.txt";

    int count;
    cout << "Введите количество элементов стека: ";
    if (!(cin >> count) || count < 0)
    {
        cout << "Ошибка: количество должно быть неотрицательным целым числом." << endl;
        return 1;
    }
    for (int index = 0; index < count; ++index)
    {
        int value;
        cout << "Элемент " << index + 1 << ": ";
        if (!(cin >> value))
        {
            cout << "Ошибка: ожидалось целое число." << endl;
            clear(stack);
            return 1;
        }
        push(stack, value);
    }
    printStack(stack, "Исходный стек (от вершины)");

    int value;
    cout << "Введите значение для добавления: ";
    if (!(cin >> value))
    {
        cout << "Ошибка: ожидалось целое число." << endl;
        clear(stack);
        return 1;
    }
    push(stack, value);
    printStack(stack, "После добавления");

    int removed = 0;
    if (!pop(stack, removed))
    {
        cout << "Ошибка: невозможно извлечь элемент из пустого стека." << endl;
        clear(stack);
        return 1;
    }
    cout << "Извлечённый элемент: " << removed << endl;
    printStack(stack, "После извлечения");

    if (!saveToFile(stack, fileName))
    {
        cout << "Ошибка записи файла." << endl;
        clear(stack);
        return 1;
    }
    clear(stack);
    printStack(stack, "После уничтожения");

    if (!loadFromFile(stack, fileName))
    {
        cout << "Ошибка восстановления стека." << endl;
        clear(stack);
        return 1;
    }
    printStack(stack, "Восстановленный стек (от вершины)");
    clear(stack);
    printStack(stack, "После итоговой очистки");
    return 0;
}
