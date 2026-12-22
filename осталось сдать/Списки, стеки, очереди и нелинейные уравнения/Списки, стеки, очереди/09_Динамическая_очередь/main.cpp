// Динамическая очередь: два указателя обозначают начало и конец,
// поэтому основные операции не требуют прохода по всем элементам.

// Динамическая очередь на односвязных узлах.
// enqueue добавляет элемент в конец, dequeue удаляет элемент из начала.
// Указатели front и rear позволяют не проходить всю очередь при добавлении.

#include <clocale>
#include <iostream>
#include <new>

using namespace std;

// Узел содержит значение и ссылку на следующий элемент.
struct QueueNode
{
    int value;
    QueueNode* next;
};

struct Queue
{
    QueueNode* front = nullptr; // Первый элемент — следующий на удаление.
    QueueNode* rear = nullptr;  // Последний элемент — место добавления.
    int size = 0;
};

// Печатаем очередь от первого элемента к последнему.
void printQueue(const Queue& queue, const char* title)
{
    cout << title;
    if (queue.front == nullptr)
    {
        cout << "Очередь пустая." << endl;
        return;
    }
    cout << "начало -> ";
    for (const QueueNode* current = queue.front; current != nullptr; current = current->next)
        cout << current->value << ' ';
    cout << "<- конец. Размер: " << queue.size << "." << endl;
}

// Добавляем элемент в конец очереди.
bool enqueue(Queue& queue, int value)
{
    QueueNode* added = new (nothrow) QueueNode{value, nullptr};
    if (added == nullptr)
    {
        cout << "Ошибка: память для элемента очереди не выделена." << endl;
        return false;
    }

    if (queue.rear == nullptr)
        queue.front = added;
    else
        queue.rear->next = added;
    queue.rear = added;
    ++queue.size;
    cout << "enqueue(" << value << "): значение добавлено в конец." << endl;
    printQueue(queue, "Состояние: ");
    return true;
}

// Удаляем элемент из начала очереди.
bool dequeue(Queue& queue, int& removedValue)
{
    if (queue.front == nullptr)
    {
        cout << "dequeue невозможен: очередь пустая, удаление пропущено." << endl;
        return false;
    }

    QueueNode* removed = queue.front;
    removedValue = removed->value;
    queue.front = removed->next;
    if (queue.front == nullptr)
        queue.rear = nullptr; // После удаления единственного узла обнуляются оба указателя.
    delete removed;
    --queue.size;

    cout << "dequeue(): из начала удалено значение " << removedValue << "." << endl;
    printQueue(queue, "Состояние: ");
    return true;
}

// Освобождаем память всех оставшихся узлов.
void clear(Queue& queue)
{
    cout << "\nУдаление всех оставшихся элементов:" << endl;
    int value;
    while (dequeue(queue, value))
    {
        // Цикл закончится, когда front станет nullptr.
    }
    cout << "Очередь полностью очищена, память освобождена." << endl;
}

// Пример операций показывает правило FIFO.
int main()
{
    setlocale(LC_ALL, "Russian");
    Queue queue;
    cout << "Демонстрация принципа FIFO: первым пришёл — первым ушёл." << endl;

    enqueue(queue, 5);
    enqueue(queue, 15);
    enqueue(queue, 25);

    int value;
    cout << "\nУдаляем один элемент. Первым должно быть удалено число 5:" << endl;
    dequeue(queue, value);

    cout << "\nДобавление нового элемента не меняет порядок старых:" << endl;
    enqueue(queue, 35);
    dequeue(queue, value);

    clear(queue);

    cout << "\nКонтрольное удаление из пустой очереди:" << endl;
    dequeue(queue, value);
    cout << "Работа с очередью завершена." << endl;
    return 0;
}
