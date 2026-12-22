// Простой односвязный список с добавлением по позиции
// и удалением первого узла с указанным значением.

// Односвязный список: создание, вставка в указанную позицию,
// удаление первого элемента с заданным значением и полное освобождение памяти.

#include <clocale>
#include <iostream>
#include <limits>
#include <new>

using namespace std;

// Узел содержит число и указатель на следующий узел.
struct Node
{
    int value;
    Node* next;
};

// Идём по ссылкам next, пока не достигнем конца списка.
void printList(const Node* head, const char* title)
{
    cout << title;
    if (head == nullptr)
    {
        cout << "Список пустой." << endl;
        return;
    }
    int position = 0;
    for (const Node* current = head; current != nullptr; current = current->next)
    {
        cout << "[" << position << ": " << current->value << "]";
        if (current->next != nullptr)
            cout << " -> ";
        ++position;
    }
    cout << ". Элементов: " << position << "." << endl;
}

// Позиции нумеруются с нуля. Вставка в позицию size означает добавление в конец.
bool insertAt(Node*& head, int position, int value)
{
    if (position < 0)
        return false;

    Node* added = new (nothrow) Node{value, nullptr};
    if (added == nullptr)
    {
        cout << "Ошибка: не удалось выделить память для нового узла." << endl;
        return false;
    }

    if (position == 0)
    {
        added->next = head;
        head = added;
        cout << "Значение " << value << " вставлено в начало списка." << endl;
        return true;
    }

    Node* previous = head;
    for (int i = 0; i < position - 1 && previous != nullptr; ++i)
        previous = previous->next;
    if (previous == nullptr)
    {
        cout << "Ошибка: позиция " << position << " находится за концом списка." << endl;
        delete added;
        return false;
    }

    added->next = previous->next;
    previous->next = added;
    cout << "Значение " << value << " вставлено в позицию " << position << "." << endl;
    return true;
}

// Находим нужное значение и исключаем его узел из цепочки.
bool removeByValue(Node*& head, int value)
{
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr && current->value != value)
    {
        previous = current;
        current = current->next;
    }
    if (current == nullptr)
    {
        cout << "Значение " << value << " не найдено. Удаление не выполнено." << endl;
        return false;
    }

    if (previous == nullptr)
        head = current->next;
    else
        previous->next = current->next;
    cout << "Узел со значением " << current->value << " удалён." << endl;
    delete current;
    return true;
}

// Последовательно удаляем все узлы и освобождаем память.
void clearList(Node*& head)
{
    int count = 0;
    while (head != nullptr)
    {
        Node* next = head->next;
        delete head;
        head = next;
        ++count;
    }
    cout << "Список очищен, освобождено узлов: " << count << "." << endl;
}

// Создаём список, выполняем вставку и удаление, затем очищаем его.
int main()
{
    setlocale(LC_ALL, "Russian");
    Node* head = nullptr;
    cout << "Односвязный список: добавление и удаление элементов." << endl;

    int n;
    cout << "Введите начальное количество элементов: ";
    cin >> n;
    if (!cin || n < 0)
    {
        cout << "Ошибка: количество должно быть неотрицательным." << endl;
        return 1;
    }

    // Создание через вставку в конец сохраняет порядок введённых значений.
    for (int i = 0; i < n; ++i)
    {
        int value;
        cout << "Значение № " << i + 1 << ": ";
        cin >> value;
        if (!cin || !insertAt(head, i, value))
        {
            cout << "Ошибка ввода или вставки начального элемента." << endl;
            clearList(head);
            return 1;
        }
    }
    printList(head, "Исходный список: ");

    int position, insertedValue;
    cout << "\nВведите позицию вставки и новое значение: ";
    cin >> position >> insertedValue;
    if (!cin || !insertAt(head, position, insertedValue))
    {
        cout << "Вставка завершилась с ошибкой." << endl;
        clearList(head);
        return 1;
    }
    printList(head, "После вставки: ");

    int removedValue;
    cout << "\nВведите значение для удаления: ";
    cin >> removedValue;
    if (!cin)
    {
        cout << "Ошибка: значение должно быть целым числом." << endl;
        clearList(head);
        return 1;
    }
    removeByValue(head, removedValue);
    printList(head, "После удаления: ");

    clearList(head);
    printList(head, "Итоговое состояние: ");
    return 0;
}
