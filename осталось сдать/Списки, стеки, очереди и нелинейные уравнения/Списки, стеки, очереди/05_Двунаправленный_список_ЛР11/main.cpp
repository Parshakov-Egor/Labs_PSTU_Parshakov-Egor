// Двунаправленный список: у каждого узла есть ссылки на соседей с обеих сторон.
// Это позволяет двигаться по списку в прямом и обратном направлении.

// Лабораторная работа № 11, вариант 16.
// Тема: информационные динамические структуры.
// Реализован двунаправленный список записей со строковым ключевым полем.
// Операции: создание, добавление K элементов в конец, удаление по ключу,
// печать, сохранение в файл, уничтожение и восстановление из файла.

#include <clocale> // Русская локаль для сообщений
#include <fstream>  // Сохранение и восстановление списка
#include <iostream> // Диалог и пояснительные сообщения
#include <limits>   // Корректный переход от cin >> к getline
#include <new>      // nothrow — проверка выделения памяти без исключения
#include <string>   // Строковый ключ записи

using namespace std;

// Узел содержит данные и два указателя: на предыдущий и следующий элементы.
// Благодаря prev удаление узла не требует отдельного поиска его предшественника.
struct Node
{
    string key;
    Node* prev;
    Node* next;
};

// Список полностью описывается указателями на начало и конец.
// tail позволяет добавлять очередной элемент в конец за одну операцию.
struct List
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

// Удаляем остаток строки перед следующим вводом через getline.
void clearLine()
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Добавление в конец учитывает два случая: пустой и непустой список.
// В обоих случаях обновляются head, tail и счётчик количества элементов.
bool append(List& list, const string& key)
{
    Node* node = new (nothrow) Node{key, list.tail, nullptr};
    if (node == nullptr)
    {
        cout << "Ошибка: память для нового узла не выделена." << endl;
        return false;
    }

    if (list.tail == nullptr)
        list.head = node;          // До этого список был пуст.
    else
        list.tail->next = node;    // Старый последний узел связывается с новым.
    list.tail = node;
    ++list.size;

    cout << "В конец добавлен ключ \"" << key
         << "\". Теперь элементов: " << list.size << "." << endl;
    return true;
}

// Создание списка сводится к последовательному добавлению введённых ключей.
bool createList(List& list)
{
    int count;
    cout << "Введите количество элементов нового списка: ";
    cin >> count;
    if (!cin || count < 1)
    {
        cout << "Ошибка: начальное количество должно быть положительным." << endl;
        return false;
    }
    clearLine();

    for (int i = 0; i < count; ++i)
    {
        cout << "Ключ элемента № " << i + 1 << ": ";
        string key;
        getline(cin, key);
        if (!cin || key.empty())
        {
            cout << "Ошибка: пустой ключ не допускается." << endl;
            return false;
        }
        if (!append(list, key))
            return false;
    }
    cout << "Создание двунаправленного списка завершено." << endl;
    return true;
}

// Печать идёт от головы к хвосту по указателям next.
// Отдельное сообщение о пустом списке позволяет проверить уничтожение.
void printList(const List& list, const char* heading)
{
    cout << "\n===== " << heading << " =====" << endl;
    if (list.head == nullptr)
    {
        cout << "Список пустой." << endl;
        return;
    }

    int position = 1;
    for (const Node* current = list.head; current != nullptr; current = current->next)
    {
        cout << position << ") \"" << current->key << "\"";
        if (current->prev != nullptr)
            cout << " [предыдущий: \"" << current->prev->key << "\"]";
        else
            cout << " [предыдущего нет]";
        if (current->next != nullptr)
            cout << " [следующий: \"" << current->next->key << "\"]";
        else
            cout << " [следующего нет]";
        cout << endl;
        ++position;
    }
    cout << "Количество элементов: " << list.size << "." << endl;
}

// Удаляем первый узел с заданным ключом.
// Рассматриваются краевые случаи: единственный узел, голова, хвост и середина.
bool removeByKey(List& list, const string& key)
{
    Node* current = list.head;
    while (current != nullptr && current->key != key)
        current = current->next;

    if (current == nullptr)
    {
        cout << "Элемент с ключом \"" << key << "\" не найден. Список не изменён." << endl;
        return false;
    }

    if (current->prev != nullptr)
        current->prev->next = current->next;
    else
        list.head = current->next;  // Удалялась голова списка.

    if (current->next != nullptr)
        current->next->prev = current->prev;
    else
        list.tail = current->prev;  // Удалялся хвост списка.

    delete current;
    --list.size;
    cout << "Первый элемент с ключом \"" << key
         << "\" удалён. Осталось элементов: " << list.size << "." << endl;
    return true;
}

// Перед записью сохраняем число элементов. При восстановлении это число
// позволяет отличить строки данных от служебной информации.
bool saveToFile(const List& list, const char* fileName)
{
    ofstream output(fileName);
    if (!output)
    {
        cout << "Ошибка: файл " << fileName << " не открыт для записи." << endl;
        return false;
    }

    output << list.size << '\n';
    for (const Node* current = list.head; current != nullptr; current = current->next)
        output << current->key << '\n';
    output.close();

    if (!output)
    {
        cout << "Ошибка: не все элементы списка были записаны." << endl;
        return false;
    }
    cout << "\nСписок сохранён в файл " << fileName
         << ". Записано элементов: " << list.size << "." << endl;
    return true;
}

// Уничтожение выполняется последовательно. Указатель next сохраняется заранее,
// поскольку после delete current обращаться к полям удалённого узла нельзя.
void destroyList(List& list)
{
    int deleted = 0;
    Node* current = list.head;
    while (current != nullptr)
    {
        Node* next = current->next;
        delete current;
        current = next;
        ++deleted;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    cout << "Память списка освобождена. Удалено узлов: " << deleted << "." << endl;
}

// Восстановление создаёт новые узлы в том же порядке, в каком они были записаны.
// Если чтение прервётся, частично созданный список уничтожается — утечки нет.
bool loadFromFile(List& list, const char* fileName)
{
    if (list.head != nullptr)
    {
        cout << "Ошибка: восстанавливать можно только в пустой список." << endl;
        return false;
    }

    ifstream input(fileName);
    if (!input)
    {
        cout << "Ошибка: файл " << fileName << " не открыт для восстановления." << endl;
        return false;
    }

    int count;
    input >> count;
    if (!input || count < 0)
    {
        cout << "Ошибка: в файле повреждено количество элементов." << endl;
        return false;
    }
    input.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; ++i)
    {
        string key;
        getline(input, key);
        if (!input || key.empty() || !append(list, key))
        {
            cout << "Ошибка: не удалось восстановить элемент № " << i + 1 << "." << endl;
            destroyList(list);
            return false;
        }
    }

    cout << "Восстановление завершено. Прочитано элементов: " << list.size << "." << endl;
    return true;
}

// Основная программа последовательно вызывает операции со списком.
int main()
{
    setlocale(LC_ALL, "Russian");
    const char* fileName = "list.txt";
    List list;

    cout << "Лабораторная работа № 11. Двунаправленный список." << endl;
    cout << "Вариант 16: удаление по строковому ключу и добавление K элементов." << endl;

    if (!createList(list))
    {
        destroyList(list);
        return 1;
    }
    printList(list, "Исходный список");

    cout << "\nВведите ключ удаляемого элемента: ";
    string keyToRemove;
    getline(cin, keyToRemove);
    if (keyToRemove.empty())
    {
        cout << "Ошибка: ключ для удаления не должен быть пустым." << endl;
        destroyList(list);
        return 1;
    }
    removeByKey(list, keyToRemove);
    printList(list, "Список после удаления");

    int k;
    cout << "\nВведите K — количество элементов для добавления в конец: ";
    cin >> k;
    if (!cin || k < 0)
    {
        cout << "Ошибка: K должно быть неотрицательным целым числом." << endl;
        destroyList(list);
        return 1;
    }
    clearLine();
    for (int i = 0; i < k; ++i)
    {
        cout << "Ключ добавляемого элемента № " << i + 1 << ": ";
        string key;
        getline(cin, key);
        if (!cin || key.empty() || !append(list, key))
        {
            cout << "Ошибка: добавление прервано." << endl;
            destroyList(list);
            return 1;
        }
    }
    if (k == 0)
        cout << "K = 0, поэтому новые элементы не добавлялись." << endl;
    printList(list, "Список после добавления K элементов");

    if (!saveToFile(list, fileName))
    {
        destroyList(list);
        return 1;
    }

    // Специально уничтожаем список до восстановления: так проверяется,
    // что файл действительно содержит достаточно данных для нового списка.
    destroyList(list);
    printList(list, "Проверка списка после уничтожения");

    if (!loadFromFile(list, fileName))
    {
        destroyList(list);
        return 1;
    }
    printList(list, "Список, восстановленный из файла");

    destroyList(list);
    printList(list, "Итоговая проверка освобождения памяти");
    cout << "\nРабота с динамическим списком завершена без сохранения узлов в памяти." << endl;
    return 0;
}
