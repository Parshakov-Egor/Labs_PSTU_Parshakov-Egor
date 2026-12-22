// Односвязный список: каждый узел хранит значение и адрес следующего узла.
// Программа показывает вставку, удаление, сохранение и восстановление списка.

#include <clocale>
#include <fstream>
#include <iostream>

using namespace std;

// Узел списка: число и указатель на следующий элемент.
struct Node
{
    int value;
    Node* next;
};

// Начало списка и его размер удобно хранить вместе.
struct SinglyList
{
    Node* head = nullptr;
    int size = 0;
};

// Добавление в конец сохраняет порядок введённых значений.
void append(SinglyList& list, int value)
{
    Node* node = new Node{value, nullptr};
    if (list.head == nullptr)
        list.head = node;
    else
    {
        Node* current = list.head;
        while (current->next != nullptr)
            current = current->next;
        current->next = node;
    }
    ++list.size;
}

// Вставка в позицию; позиции нумеруются с нуля.
bool insertAt(SinglyList& list, int position, int value)
{
    if (position < 0 || position > list.size)
        return false;

    Node* node = new Node{value, nullptr};
    if (position == 0)
    {
        node->next = list.head;
        list.head = node;
    }
    else
    {
        Node* previous = list.head;
        for (int index = 1; index < position; ++index)
            previous = previous->next;
        node->next = previous->next;
        previous->next = node;
    }
    ++list.size;
    return true;
}

// Удаление узла с изменением связи предыдущего элемента.
bool removeAt(SinglyList& list, int position)
{
    if (position < 0 || position >= list.size)
        return false;

    Node* removed = list.head;
    if (position == 0)
        list.head = removed->next;
    else
    {
        Node* previous = list.head;
        for (int index = 1; index < position; ++index)
            previous = previous->next;
        removed = previous->next;
        previous->next = removed->next;
    }
    delete removed;
    --list.size;
    return true;
}

// Проход от первого узла до nullptr и вывод всех значений.
void printList(const SinglyList& list, const char* title)
{
    cout << title << " (" << list.size << "): ";
    if (list.head == nullptr)
        cout << "список пуст";
    for (Node* current = list.head; current != nullptr; current = current->next)
        cout << current->value << " ";
    cout << endl;
}

// Освобождение памяти всех узлов списка.
void clear(SinglyList& list)
{
    while (list.head != nullptr)
    {
        Node* removed = list.head;
        list.head = list.head->next;
        delete removed;
    }
    list.size = 0;
}

// Сначала сохраняется количество, затем значения по одному в строке.
bool saveToFile(const SinglyList& list, const char* fileName)
{
    ofstream output(fileName);
    if (!output)
        return false;
    output << list.size << '\n';
    for (Node* current = list.head; current != nullptr; current = current->next)
        output << current->value << '\n';
    return static_cast<bool>(output);
}

// Список заново создаётся по данным файла.
bool loadFromFile(SinglyList& list, const char* fileName)
{
    ifstream input(fileName);
    int count;
    if (!input || !(input >> count) || count < 0)
        return false;

    SinglyList restored;
    for (int index = 0; index < count; ++index)
    {
        int value;
        if (!(input >> value))
        {
            clear(restored);
            return false;
        }
        append(restored, value);
    }
    clear(list);
    list.head = restored.head;
    list.size = restored.size;
    restored.head = nullptr;
    restored.size = 0;
    return true;
}

// Последовательно демонстрируем все операции со списком.
int main()
{
    setlocale(LC_ALL, "Russian");
    SinglyList list;
    const char* fileName = "singly_list.txt";

    int count;
    cout << "Введите количество элементов списка: ";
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
            clear(list);
            return 1;
        }
        append(list, value);
    }
    printList(list, "Исходный список");

    int position;
    int value;
    cout << "Введите позицию и значение для вставки: ";
    if (!(cin >> position >> value) || !insertAt(list, position, value))
    {
        cout << "Ошибка: недопустимые данные вставки." << endl;
        clear(list);
        return 1;
    }
    printList(list, "После вставки");

    cout << "Введите позицию удаляемого элемента: ";
    if (!(cin >> position) || !removeAt(list, position))
    {
        cout << "Ошибка: недопустимая позиция удаления." << endl;
        clear(list);
        return 1;
    }
    printList(list, "После удаления");

    if (!saveToFile(list, fileName))
    {
        cout << "Ошибка записи файла." << endl;
        clear(list);
        return 1;
    }
    clear(list);
    printList(list, "После уничтожения");

    if (!loadFromFile(list, fileName))
    {
        cout << "Ошибка восстановления списка." << endl;
        clear(list);
        return 1;
    }
    printList(list, "Восстановленный список");
    clear(list);
    printList(list, "После итоговой очистки");
    return 0;
}
