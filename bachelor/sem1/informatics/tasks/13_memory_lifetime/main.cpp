// Дополнительное задание 13.
// Демонстрация времени жизни динамической памяти и парности new/delete.

#include <clocale>
#include <iostream>

using namespace std;

// Деструктор выводит сообщение, поэтому момент удаления объекта виден на экране.
struct Noisy
{
    ~Noisy()
    {
        cout << "Деструктор Noisy вызван: объект корректно удалён." << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Демонстрация освобождения динамической памяти." << endl;
    cout << "Сначала рассмотрим удаление отдельного объекта." << endl;

    Noisy* firstObject = new Noisy;
    cout << "Первый объект создан операцией new." << endl;
    delete firstObject;
    firstObject = nullptr;
    cout << "Указатель первого объекта обнулён.\n" << endl;

    const int ELEMENTS = 100000;
    int* data = new int[ELEMENTS];
    cout << "Создан динамический массив из " << ELEMENTS << " целых чисел." << endl;

    for (int i = 0; i < ELEMENTS; i += 1000)
        data[i] = i;

    cout << "Последний заполненный элемент: " << data[ELEMENTS - 1000] << endl;
    delete[] data;
    data = nullptr;
    cout << "Массив удалён операцией delete[], указатель обнулён.\n" << endl;

    Noisy* secondObject = new Noisy;
    cout << "Второй объект Noisy создан операцией new." << endl;
    delete secondObject;
    secondObject = nullptr;
    cout << "Второй объект удалён, его указатель обнулён." << endl;

    cout << "\nПрограмма подходит к концу." << endl;
    cout << "Каждому new соответствует delete, а new[] — delete[]." << endl;
    cout << "Вся выделенная память освобождена до завершения программы." << endl;

    return 0;
}
