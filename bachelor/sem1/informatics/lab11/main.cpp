#include <clocale>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct SinglyList
{
    struct Node
    {
        int value;
        Node* next;
    };

    Node* head = nullptr;
    int size = 0;

    ~SinglyList() { clear(false); }

    void print(const string& title = "односвязный список") const
    {
        cout << "Состояние (" << title << ", " << size << "): ";
        for (Node* current = head; current != nullptr; current = current->next)
            cout << current->value << ' ';
        if (head == nullptr)
            cout << "пусто";
        cout << '\n';
    }

    void clear(bool announce = true)
    {
        while (head != nullptr)
        {
            Node* removed = head;
            head = head->next;
            delete removed;
        }
        size = 0;
        if (announce)
            cout << "Память освобождена. Состояние: пусто.\n";
    }

    void pushFront(int value)
    {
        cout << "Поэтапные шаги: новый узел связывается с прежней головой.\n";
        head = new Node{value, head};
        ++size;
        print();
    }

    void pushBack(int value)
    {
        cout << "Поэтапные шаги: добавление в конец.\n";
        Node* node = new Node{value, nullptr};
        if (head == nullptr)
            head = node;
        else
        {
            Node* current = head;
            while (current->next != nullptr)
            {
                cout << "Указатель переходит от " << current->value << " к следующему узлу.\n";
                current = current->next;
            }
            current->next = node;
        }
        ++size;
        print();
    }

    bool insertAt(int index, int value)
    {
        if (index < 0 || index > size)
        {
            cout << "Ошибка: индекс вставки вне допустимого диапазона.\n";
            return false;
        }
        if (index == 0)
        {
            pushFront(value);
            return true;
        }
        if (index == size)
        {
            pushBack(value);
            return true;
        }
        cout << "Поэтапные шаги: поиск узла перед позицией " << index << ".\n";
        Node* previous = head;
        for (int i = 1; i < index; ++i)
        {
            previous = previous->next;
            cout << "Пройден узел " << previous->value << ".\n";
        }
        Node* node = new Node{value, previous->next};
        previous->next = node;
        ++size;
        print();
        return true;
    }

    bool removeAt(int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Ошибка: индекс удаления вне допустимого диапазона.\n";
            return false;
        }
        cout << "Поэтапные шаги: удаление позиции " << index << ".\n";
        Node* removed = head;
        if (index == 0)
            head = removed->next;
        else
        {
            Node* previous = head;
            for (int i = 1; i < index; ++i)
            {
                previous = previous->next;
                cout << "Указатель перемещён к узлу " << previous->value << ".\n";
            }
            removed = previous->next;
            previous->next = removed->next;
        }
        cout << "Удаляется значение " << removed->value << ".\n";
        delete removed;
        --size;
        print();
        return true;
    }

    bool removeValue(int value)
    {
        const int index = find(value);
        if (index < 0)
        {
            cout << "Значение не найдено; структура не изменена.\n";
            return false;
        }
        return removeAt(index);
    }

    int find(int value) const
    {
        cout << "Поэтапные шаги: последовательный поиск значения " << value << ".\n";
        int index = 0;
        for (Node* current = head; current != nullptr; current = current->next)
        {
            cout << "Проверяется индекс " << index << ", значение " << current->value << ".\n";
            if (current->value == value)
                return index;
            ++index;
        }
        return -1;
    }

    void removeEven()
    {
        cout << "Дополнительная операция: удаление чётных значений.\n";
        int index = 0;
        while (index < size)
        {
            Node* current = head;
            for (int i = 0; i < index; ++i)
                current = current->next;
            if (current->value % 2 == 0)
                removeAt(index);
            else
                ++index;
        }
        print();
    }

    void variant16() { removeEven(); }

    bool save(const string& fileName) const
    {
        ofstream output(fileName);
        if (!output)
        {
            cout << "Ошибка открытия файла для сохранения.\n";
            return false;
        }
        output << size << '\n';
        for (Node* current = head; current != nullptr; current = current->next)
            output << current->value << '\n';
        cout << "Сохранение завершено: " << fileName << ".\n";
        return static_cast<bool>(output);
    }

    bool load(const string& fileName)
    {
        ifstream input(fileName);
        int count;
        if (!input || !(input >> count) || count < 0)
        {
            cout << "Ошибка чтения файла.\n";
            return false;
        }
        clear(false);
        for (int i = 0; i < count; ++i)
        {
            int value;
            if (!(input >> value))
            {
                clear(false);
                cout << "Ошибка: файл содержит недостаточно данных.\n";
                return false;
            }
            pushBack(value);
        }
        cout << "Восстановление завершено: " << fileName << ".\n";
        print();
        return true;
    }
};

struct DoublyList
{
    struct Node
    {
        int value;
        Node* prev;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    ~DoublyList() { clear(false); }

    void print(const string& title = "двусвязный список") const
    {
        cout << "Состояние (" << title << ", " << size << "): ";
        for (Node* current = head; current != nullptr; current = current->next)
            cout << current->value << ' ';
        if (head == nullptr)
            cout << "пусто";
        cout << '\n';
    }

    void clear(bool announce = true)
    {
        Node* current = head;
        while (current != nullptr)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
        if (announce)
            cout << "Память освобождена. Состояние: пусто.\n";
    }

    void pushFront(int value)
    {
        cout << "Поэтапные шаги: новый узел становится головой.\n";
        Node* node = new Node{value, nullptr, head};
        if (head != nullptr)
            head->prev = node;
        else
            tail = node;
        head = node;
        ++size;
        print();
    }

    void pushBack(int value)
    {
        cout << "Поэтапные шаги: новый узел связывается с прежним хвостом.\n";
        Node* node = new Node{value, tail, nullptr};
        if (tail != nullptr)
            tail->next = node;
        else
            head = node;
        tail = node;
        ++size;
        print();
    }

    bool insertAt(int index, int value)
    {
        if (index < 0 || index > size)
        {
            cout << "Ошибка: индекс вставки вне допустимого диапазона.\n";
            return false;
        }
        if (index == 0)
        {
            pushFront(value);
            return true;
        }
        if (index == size)
        {
            pushBack(value);
            return true;
        }
        cout << "Поэтапные шаги: движение от головы к позиции " << index << ".\n";
        Node* current = head;
        for (int i = 0; i < index; ++i)
        {
            current = current->next;
            cout << "Проверен узел со значением " << current->value << ".\n";
        }
        Node* node = new Node{value, current->prev, current};
        current->prev->next = node;
        current->prev = node;
        ++size;
        print();
        return true;
    }

    bool removeAt(int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Ошибка: индекс удаления вне допустимого диапазона.\n";
            return false;
        }
        cout << "Поэтапные шаги: поиск удаляемого узла.\n";
        Node* current = head;
        for (int i = 0; i < index; ++i)
        {
            current = current->next;
            cout << "Переход по next к значению " << current->value << ".\n";
        }
        if (current->prev != nullptr)
            current->prev->next = current->next;
        else
            head = current->next;
        if (current->next != nullptr)
            current->next->prev = current->prev;
        else
            tail = current->prev;
        cout << "Связи prev и next перестроены; удаляется " << current->value << ".\n";
        delete current;
        --size;
        print();
        return true;
    }

    int find(int value) const
    {
        cout << "Поэтапные шаги: поиск ключа " << value << ".\n";
        int index = 0;
        for (Node* current = head; current != nullptr; current = current->next)
        {
            cout << "Индекс " << index << ", ключ " << current->value << ".\n";
            if (current->value == value)
                return index;
            ++index;
        }
        return -1;
    }

    bool removeValue(int value)
    {
        const int index = find(value);
        if (index < 0)
        {
            cout << "Ключ не найден; список не изменён.\n";
            return false;
        }
        return removeAt(index);
    }

    void variant16()
    {
        int key;
        int count;
        cout << "Вариант 16: введите удаляемый ключ и количество K: ";
        cin >> key >> count;
        if (!cin || count < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: K должно быть неотрицательным.\n";
            return;
        }
        removeValue(key);
        for (int i = 0; i < count; ++i)
        {
            int value;
            cout << "Новый элемент " << i + 1 << ": ";
            cin >> value;
            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода; добавление остановлено.\n";
                return;
            }
            pushBack(value);
        }
    }

    bool save(const string& fileName) const
    {
        ofstream output(fileName);
        if (!output)
        {
            cout << "Ошибка открытия файла для сохранения.\n";
            return false;
        }
        output << size << '\n';
        for (Node* current = head; current != nullptr; current = current->next)
            output << current->value << '\n';
        cout << "Сохранение завершено: " << fileName << ".\n";
        return static_cast<bool>(output);
    }

    bool load(const string& fileName)
    {
        ifstream input(fileName);
        int count;
        if (!input || !(input >> count) || count < 0)
        {
            cout << "Ошибка чтения файла.\n";
            return false;
        }
        clear(false);
        for (int i = 0; i < count; ++i)
        {
            int value;
            if (!(input >> value))
            {
                clear(false);
                cout << "Ошибка: файл содержит недостаточно данных.\n";
                return false;
            }
            pushBack(value);
        }
        cout << "Восстановление завершено: " << fileName << ".\n";
        print();
        return true;
    }
};

struct Stack
{
    SinglyList list;

    void print(const string& title = "стек, от вершины") const { list.print(title); }
    void clear(bool announce = true) { list.clear(announce); }
    void pushFront(int value) { list.pushBack(value); }
    void pushBack(int value) { list.pushFront(value); }
    bool insertAt(int index, int value) { return list.insertAt(index, value); }
    bool removeAt(int index) { return list.removeAt(index); }
    bool removeValue(int value) { return list.removeValue(value); }
    int find(int value) const { return list.find(value); }
    void variant16() { list.removeEven(); }
    bool save(const string& fileName) const { return list.save(fileName); }
    bool load(const string& fileName) { return list.load(fileName); }
};

struct Queue
{
    SinglyList list;

    void print(const string& title = "очередь, от начала") const { list.print(title); }
    void clear(bool announce = true) { list.clear(announce); }
    void pushFront(int value) { list.pushFront(value); }
    void pushBack(int value) { list.pushBack(value); }
    bool insertAt(int index, int value) { return list.insertAt(index, value); }
    bool removeAt(int index) { return list.removeAt(index); }
    bool removeValue(int value) { return list.removeValue(value); }
    int find(int value) const { return list.find(value); }
    void variant16() { list.removeEven(); }
    bool save(const string& fileName) const { return list.save(fileName); }
    bool load(const string& fileName) { return list.load(fileName); }
};

template <typename Structure>
void runStructure(Structure& structure, const string& title)
{
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n" << title << "\n"
             << "1 — создать; 2 — печать; 3 — добавить в начало; 4 — добавить в конец;\n"
             << "5 — вставка по индексу; 6 — удаление по индексу; 7 — удаление по значению;\n"
             << "8 — поиск; 9 — вариант 16 / дополнительная операция; 10 — сохранить;\n"
             << "11 — восстановить; 12 — очистить; 0 — вернуться к выбору структуры\n";
        cout << "Операция: ";
        cin >> choice;
        if (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: ожидался номер операции.\n";
            continue;
        }
        if (choice == 1)
        {
            int count;
            cout << "Количество элементов (0–100): ";
            cin >> count;
            if (!cin || count < 0 || count > 100)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка: недопустимое количество.\n";
                continue;
            }
            structure.clear(false);
            for (int i = 0; i < count; ++i)
            {
                int value;
                cout << "Элемент " << i + 1 << ": ";
                cin >> value;
                if (!cin)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Ошибка: создание прервано.\n";
                    break;
                }
                structure.pushBack(value);
            }
        }
        else if (choice == 2)
            structure.print();
        else if (choice == 3 || choice == 4)
        {
            int value;
            cout << "Значение: ";
            cin >> value;
            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода значения.\n";
                continue;
            }
            if (choice == 3)
                structure.pushFront(value);
            else
                structure.pushBack(value);
        }
        else if (choice == 5)
        {
            int index;
            int value;
            cout << "Индекс и значение: ";
            cin >> index >> value;
            if (cin)
                structure.insertAt(index, value);
            else
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
            }
        }
        else if (choice == 6)
        {
            int index;
            cout << "Индекс: ";
            cin >> index;
            if (cin)
                structure.removeAt(index);
            else
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
            }
        }
        else if (choice == 7 || choice == 8)
        {
            int value;
            cout << "Значение: ";
            cin >> value;
            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                continue;
            }
            if (choice == 7)
                structure.removeValue(value);
            else
            {
                const int index = structure.find(value);
                if (index >= 0)
                    cout << "Найден индекс " << index << ".\n";
                else
                    cout << "Значение не найдено.\n";
            }
        }
        else if (choice == 9)
            structure.variant16();
        else if (choice == 10 || choice == 11)
        {
            string fileName;
            cout << "Имя файла: ";
            cin >> fileName;
            if (choice == 10)
                structure.save(fileName);
            else
                structure.load(fileName);
        }
        else if (choice == 12)
            structure.clear();
        else if (choice != 0)
            cout << "Неизвестная операция.\n";
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    cout << "Лабораторная работа 11.1–11.3. Вариант 16\n";
    cout << "1 — односвязный список; 2 — двусвязный список; 3 — стек; 4 — очередь; 0 — выход\n";
    cout << "Выберите структуру: ";
    int choice;
    cin >> choice;
    if (!cin)
        return 0;
    if (choice == 1)
    {
        SinglyList structure;
        runStructure(structure, "11.1. Односвязный список");
    }
    else if (choice == 2)
    {
        DoublyList structure;
        runStructure(structure, "11.2. Двусвязный список");
    }
    else if (choice == 3)
    {
        Stack structure;
        runStructure(structure, "11.3. Стек");
    }
    else if (choice == 4)
    {
        Queue structure;
        runStructure(structure, "11.3. Очередь");
    }
    else if (choice != 0)
        cout << "Неизвестный тип структуры.\n";
    return 0;
}
