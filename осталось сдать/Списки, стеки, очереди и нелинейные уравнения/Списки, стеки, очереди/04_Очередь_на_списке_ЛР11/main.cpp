// Очередь на односвязном списке работает по правилу FIFO:
// добавление выполняется в конец, а удаление — из начала.

#include <clocale>
#include <fstream>
#include <iostream>

using namespace std;

// Узел очереди содержит значение и адрес следующего узла.
struct Node
{
    int value;
    Node* next;
};

// head — начало очереди, tail — её конец.
struct Queue
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

// Присоединяем новый узел после текущего последнего.
void enqueue(Queue& queue, int value)
{
    Node* node = new Node{value, nullptr};
    if (queue.tail == nullptr)
        queue.head = node;
    else
        queue.tail->next = node;
    queue.tail = node;
    ++queue.size;
}

// Удаляем первый узел; при опустении обнуляем и tail.
bool dequeue(Queue& queue, int& value)
{
    if (queue.head == nullptr)
        return false;
    Node* removed = queue.head;
    value = removed->value;
    queue.head = removed->next;
    if (queue.head == nullptr)
        queue.tail = nullptr;
    delete removed;
    --queue.size;
    return true;
}

// Выводим значения от начала очереди к концу.
void printQueue(const Queue& queue, const char* title)
{
    cout << title << " (" << queue.size << "): ";
    if (queue.head == nullptr)
        cout << "очередь пуста";
    for (Node* current = queue.head; current != nullptr; current = current->next)
        cout << current->value << " ";
    cout << endl;
}

// Удаляем элементы, пока очередь не опустеет.
void clear(Queue& queue)
{
    int ignored = 0;
    while (dequeue(queue, ignored))
    {
    }
}

// В файл записываются размер и элементы в порядке очереди.
bool saveToFile(const Queue& queue, const char* fileName)
{
    ofstream output(fileName);
    if (!output)
        return false;
    output << queue.size << '\n';
    for (Node* current = queue.head; current != nullptr; current = current->next)
        output << current->value << '\n';
    return static_cast<bool>(output);
}

// Восстанавливаем очередь последовательными добавлениями в конец.
bool loadFromFile(Queue& queue, const char* fileName)
{
    ifstream input(fileName);
    int count;
    if (!input || !(input >> count) || count < 0)
        return false;

    Queue restored;
    for (int index = 0; index < count; ++index)
    {
        int value;
        if (!(input >> value))
        {
            clear(restored);
            return false;
        }
        enqueue(restored, value);
    }
    clear(queue);
    queue.head = restored.head;
    queue.tail = restored.tail;
    queue.size = restored.size;
    restored.head = nullptr;
    restored.tail = nullptr;
    restored.size = 0;
    return true;
}

// Демонстрация операций очереди и сохранения данных.
int main()
{
    setlocale(LC_ALL, "Russian");
    Queue queue;
    const char* fileName = "queue.txt";

    int count;
    cout << "Введите количество элементов очереди: ";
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
            clear(queue);
            return 1;
        }
        enqueue(queue, value);
    }
    printQueue(queue, "Исходная очередь");

    int value;
    cout << "Введите значение для добавления: ";
    if (!(cin >> value))
    {
        cout << "Ошибка: ожидалось целое число." << endl;
        clear(queue);
        return 1;
    }
    enqueue(queue, value);
    printQueue(queue, "После добавления");

    int removed = 0;
    if (!dequeue(queue, removed))
    {
        cout << "Ошибка: невозможно удалить элемент из пустой очереди." << endl;
        clear(queue);
        return 1;
    }
    cout << "Удалённый элемент: " << removed << endl;
    printQueue(queue, "После удаления");

    if (!saveToFile(queue, fileName))
    {
        cout << "Ошибка записи файла." << endl;
        clear(queue);
        return 1;
    }
    clear(queue);
    printQueue(queue, "После уничтожения");

    if (!loadFromFile(queue, fileName))
    {
        cout << "Ошибка восстановления очереди." << endl;
        clear(queue);
        return 1;
    }
    printQueue(queue, "Восстановленная очередь");
    clear(queue);
    printQueue(queue, "После итоговой очистки");
    return 0;
}
