// Динамический стек: память под узлы выделяется при добавлении
// и освобождается при извлечении элементов.

// Динамический стек на односвязных узлах.
// Реализованы операции push (добавить), pop (извлечь), печать и очистка.
// Последний добавленный элемент всегда находится на вершине и извлекается первым.

#include <clocale>
#include <iostream>
#include <new>

using namespace std;

// Узел стека хранит значение и адрес узла под ним.
// Для работы достаточно знать вершину и число элементов.
struct StackNode
{
    int value;
    StackNode* previous; // Указатель на элемент непосредственно под текущим.
};

struct Stack
{
    StackNode* top = nullptr;
    int size = 0;
};

// Печатаем стек сверху вниз.
void printStack(const Stack& stack, const char* title)
{
    cout << title;
    if (stack.top == nullptr)
    {
        cout << "Стек пуст." << endl;
        return;
    }
    cout << "вершина -> ";
    for (const StackNode* current = stack.top; current != nullptr; current = current->previous)
        cout << current->value << ' ';
    cout << "| дно. Размер: " << stack.size << "." << endl;
}

// Добавление нового элемента на вершину.
bool push(Stack& stack, int value)
{
    StackNode* added = new (nothrow) StackNode{value, stack.top};
    if (added == nullptr)
    {
        cout << "Ошибка: память для элемента стека не выделена." << endl;
        return false;
    }
    stack.top = added;
    ++stack.size;
    cout << "push(" << value << "): элемент помещён на вершину." << endl;
    printStack(stack, "Состояние: ");
    return true;
}

// Извлечение верхнего элемента; пустой стек обрабатывается отдельно.
bool pop(Stack& stack, int& removedValue)
{
    if (stack.top == nullptr)
    {
        cout << "pop невозможен: стек пуст, операция корректно пропущена." << endl;
        return false;
    }

    StackNode* removed = stack.top;
    removedValue = removed->value;
    stack.top = removed->previous;
    delete removed;
    --stack.size;
    cout << "pop(): извлечено значение " << removedValue << "." << endl;
    printStack(stack, "Состояние: ");
    return true;
}

// Освобождаем память через повторные извлечения.
void clear(Stack& stack)
{
    cout << "\nОчистка стека:" << endl;
    int value;
    while (pop(stack, value))
    {
        // Все узлы удаляются через ту же операцию pop, что используется в работе.
    }
    cout << "Очистка закончена. Указатель вершины равен nullptr." << endl;
}

// Пример заранее заданных операций наглядно показывает правило LIFO.
int main()
{
    setlocale(LC_ALL, "Russian");
    Stack stack;
    cout << "Демонстрация принципа LIFO: последним пришёл — первым ушёл." << endl;

    push(stack, 10);
    push(stack, 20);
    push(stack, 30);

    int value;
    cout << "\nВыполняется одно извлечение:" << endl;
    pop(stack, value);
    cout << "Следующим должно быть извлечено 20, поскольку 30 уже удалено." << endl;

    cout << "\nДобавляем новый элемент после извлечения:" << endl;
    push(stack, 40);
    pop(stack, value);

    clear(stack);

    // Дополнительный pop проверяет обработку пустой структуры без аварии.
    cout << "\nКонтрольная попытка извлечения из пустого стека:" << endl;
    pop(stack, value);
    cout << "Работа со стеком завершена." << endl;
    return 0;
}
