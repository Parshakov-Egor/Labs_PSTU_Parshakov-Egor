// Лабораторная работа № 8, вариант 16.
// Тема: блоковый ввод-вывод.
// Программа хранит сведения о владельцах автомобилей в двоичном файле.
// Каждая запись записывается и читается целиком функциями fwrite и fread.

// MSVC отмечает стандартные функции fopen как устаревшие; используется именно
// переносимый интерфейс языка C, поэтому данное предупреждение отключено.
#define _CRT_SECURE_NO_WARNINGS

#include <clocale>  // setlocale — русские сообщения в консоли
#include <cstdio>   // FILE, fopen, fclose, fread, fwrite, remove, rename
#include <cstring>  // strcmp, memcpy — работа с символьными массивами
#include <iostream> // cin, cout — диалог с пользователем
#include <limits>   // numeric_limits — очистка строки ввода
#include <string>   // string — временное хранение введённой строки

using namespace std;

// Все строки имеют фиксированную длину.
// Это важно: sizeof(Owner) одинаков для каждой записи, поэтому структуру
// можно безопасно читать и записывать блоками в двоичный файл.
struct Owner
{
    char surname[40];         // Фамилия владельца
    char name[40];            // Имя владельца
    char patronymic[40];      // Отчество владельца
    char carNumber[20];       // Номер автомобиля — ключ для удаления
    char phone[20];           // Контактный телефон
    char passportNumber[20];  // Номер технического паспорта
};

// Результат fread должен различать успех, нормальный конец и ошибку.
// Отдельный тип не позволяет принять повреждённую неполную запись за конец файла.
enum class ReadResult
{
    Success,
    EndOfFile,
    Error
};

void clearLine()
{
    // После cin >> count удаляем перевод строки перед первым getline.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Читаем непустую строку и гарантируем, что она помещается в char-массив.
bool readText(const char* prompt, char* destination, size_t capacity)
{
    cout << prompt;
    string value;
    getline(cin, value);

    if (!cin || value.empty() || value.size() >= capacity)
    {
        cout << "Ошибка: строка пуста или превышает допустимую длину "
             << capacity - 1 << " символов." << endl;
        return false;
    }

    // Копирование выполняется после проверки длины, включая нулевой символ.
    memcpy(destination, value.c_str(), value.size() + 1);
    return true;
}

// Последовательно заполняем все шесть полей одной структуры.
bool readOwner(Owner& owner)
{
    return readText("Фамилия: ", owner.surname, sizeof(owner.surname))
        && readText("Имя: ", owner.name, sizeof(owner.name))
        && readText("Отчество: ", owner.patronymic, sizeof(owner.patronymic))
        && readText("Номер автомобиля: ", owner.carNumber, sizeof(owner.carNumber))
        && readText("Телефон: ", owner.phone, sizeof(owner.phone))
        && readText("Номер техпаспорта: ", owner.passportNumber,
                    sizeof(owner.passportNumber));
}

// fwrite получает адрес структуры, размер одного блока и число блоков.
// Возвращаемое значение 1 означает, что вся структура записана полностью.
bool writeRecord(FILE* output, const Owner& owner)
{
    return fwrite(&owner, sizeof(Owner), 1, output) == 1;
}

// Читаем блоки по одному байту, чтобы обнаружить не только отсутствие записи,
// но и повреждённый хвост файла, размер которого меньше sizeof(Owner).
ReadResult readRecord(FILE* input, Owner& owner)
{
    size_t bytesRead = fread(&owner, 1, sizeof(Owner), input);
    if (bytesRead == sizeof(Owner))
        return ReadResult::Success;
    if (bytesRead == 0 && feof(input))
        return ReadResult::EndOfFile;
    return ReadResult::Error;
}

// Формируем новый двоичный файл с нуля. Режим "wb" означает binary + write.
bool createFile(const char* fileName)
{
    FILE* output = fopen(fileName, "wb");
    if (output == nullptr)
    {
        cout << "Ошибка: не удалось создать файл " << fileName << "." << endl;
        return false;
    }

    int count;
    cout << "Введите количество владельцев (не менее 1): ";
    cin >> count;
    if (!cin || count < 1)
    {
        cout << "Ошибка: количество должно быть положительным целым числом." << endl;
        fclose(output);
        return false;
    }
    clearLine();

    for (int i = 0; i < count; ++i)
    {
        cout << "\nЗапись № " << i + 1 << " из " << count << "." << endl;
        Owner owner{};  // Нулевая инициализация очищает все символьные массивы.
        if (!readOwner(owner) || !writeRecord(output, owner))
        {
            cout << "Ошибка при вводе или записи структуры." << endl;
            fclose(output);
            return false;
        }
        cout << "Запись владельца " << owner.surname
             << " успешно добавлена в двоичный файл." << endl;
    }

    if (fclose(output) != 0)
    {
        cout << "Ошибка: файл не удалось корректно закрыть после записи." << endl;
        return false;
    }

    cout << "\nФормирование завершено: записано структур — " << count << "." << endl;
    return true;
}

// Печатаем файл последовательно, пока fread не дойдёт до конца.
bool printFile(const char* fileName, const char* heading)
{
    FILE* input = fopen(fileName, "rb");
    if (input == nullptr)
    {
        cout << "Ошибка: файл " << fileName << " не открывается для чтения." << endl;
        return false;
    }

    cout << "\n===== " << heading << " =====" << endl;
    Owner owner{};
    int number = 0;
    ReadResult status;
    while ((status = readRecord(input, owner)) == ReadResult::Success)
    {
        ++number;
        cout << "\nВладелец № " << number << endl;
        cout << "ФИО: " << owner.surname << ' ' << owner.name << ' '
             << owner.patronymic << endl;
        cout << "Номер автомобиля: " << owner.carNumber << endl;
        cout << "Телефон: " << owner.phone << endl;
        cout << "Номер техпаспорта: " << owner.passportNumber << endl;
    }

    if (status == ReadResult::Error)
    {
        cout << "Ошибка: повреждена последняя запись или произошёл сбой чтения." << endl;
        fclose(input);
        return false;
    }
    fclose(input);

    if (number == 0)
        cout << "Файл не содержит записей." << endl;
    else
        cout << "\nВсего выведено записей: " << number << "." << endl;
    return true;
}

// Удаляем первый элемент с заданным номером автомобиля.
// Прямое удаление из середины двоичного файла невозможно, поэтому все
// сохраняемые записи переписываются во временный файл.
bool deleteByCarNumber(const char* fileName, const char* temporaryName)
{
    FILE* input = fopen(fileName, "rb");
    FILE* output = fopen(temporaryName, "wb");
    if (input == nullptr || output == nullptr)
    {
        cout << "Ошибка: не удалось открыть файлы для удаления записи." << endl;
        if (input != nullptr) fclose(input);
        if (output != nullptr) fclose(output);
        return false;
    }

    char wantedNumber[20];
    cout << "\nВведите номер автомобиля для удаления: ";
    string number;
    getline(cin, number);
    if (number.empty() || number.size() >= sizeof(wantedNumber))
    {
        cout << "Ошибка: некорректный номер автомобиля." << endl;
        fclose(input);
        fclose(output);
        return false;
    }
    memcpy(wantedNumber, number.c_str(), number.size() + 1);

    Owner owner{};
    bool deleted = false;
    int kept = 0;
    ReadResult status;
    while ((status = readRecord(input, owner)) == ReadResult::Success)
    {
        if (!deleted && strcmp(owner.carNumber, wantedNumber) == 0)
        {
            deleted = true;
            cout << "Найдена запись владельца " << owner.surname
                 << ". Она не переносится в новый файл." << endl;
            continue;
        }
        if (!writeRecord(output, owner))
        {
            cout << "Ошибка записи во временный файл." << endl;
            fclose(input);
            fclose(output);
            return false;
        }
        ++kept;
    }

    bool copyFailed = status == ReadResult::Error || ferror(output) != 0;
    if (fclose(input) != 0 || fclose(output) != 0)
        copyFailed = true;
    if (copyFailed)
    {
        cout << "Ошибка при копировании файла." << endl;
        return false;
    }

    if (!deleted)
    {
        remove(temporaryName);
        cout << "Запись с номером " << wantedNumber << " не найдена. Файл не изменён." << endl;
        return true;
    }

    // Сначала удаляем прежний файл, затем переименовываем временный.
    if (remove(fileName) != 0 || rename(temporaryName, fileName) != 0)
    {
        cout << "Ошибка: не удалось заменить исходный файл." << endl;
        return false;
    }
    cout << "Удаление выполнено. Осталось записей: " << kept << "." << endl;
    return true;
}

// Вставляем две новые записи непосредственно перед первой записью
// с указанной фамилией. Остальные элементы сохраняют прежний порядок.
bool insertTwoBeforeSurname(const char* fileName, const char* temporaryName)
{
    FILE* input = fopen(fileName, "rb");
    FILE* output = fopen(temporaryName, "wb");
    if (input == nullptr || output == nullptr)
    {
        cout << "Ошибка: не удалось открыть файлы для добавления записей." << endl;
        if (input != nullptr) fclose(input);
        if (output != nullptr) fclose(output);
        return false;
    }

    string surname;
    cout << "\nВведите фамилию, перед которой нужно добавить два элемента: ";
    getline(cin, surname);
    if (surname.empty())
    {
        cout << "Ошибка: фамилия не может быть пустой." << endl;
        fclose(input);
        fclose(output);
        return false;
    }

    Owner first{}, second{};
    cout << "\nДанные первого добавляемого владельца:" << endl;
    if (!readOwner(first))
    {
        fclose(input);
        fclose(output);
        return false;
    }
    cout << "\nДанные второго добавляемого владельца:" << endl;
    if (!readOwner(second))
    {
        fclose(input);
        fclose(output);
        return false;
    }

    Owner current{};
    bool inserted = false;
    ReadResult status;
    while ((status = readRecord(input, current)) == ReadResult::Success)
    {
        if (!inserted && surname == current.surname)
        {
            if (!writeRecord(output, first) || !writeRecord(output, second))
            {
                cout << "Ошибка записи добавляемых структур." << endl;
                fclose(input);
                fclose(output);
                return false;
            }
            inserted = true;
            cout << "Два новых элемента записаны перед владельцем "
                 << current.surname << "." << endl;
        }
        if (!writeRecord(output, current))
        {
            cout << "Ошибка копирования очередной структуры." << endl;
            fclose(input);
            fclose(output);
            return false;
        }
    }

    bool copyFailed = status == ReadResult::Error || ferror(output) != 0;
    if (fclose(input) != 0 || fclose(output) != 0)
        copyFailed = true;
    if (copyFailed)
    {
        cout << "Ошибка при копировании исходного файла." << endl;
        return false;
    }

    if (!inserted)
    {
        remove(temporaryName);
        cout << "Фамилия " << surname << " не найдена. Добавление отменено." << endl;
        return true;
    }
    if (remove(fileName) != 0 || rename(temporaryName, fileName) != 0)
    {
        cout << "Ошибка: не удалось заменить файл после добавления." << endl;
        return false;
    }
    cout << "Добавление завершено успешно." << endl;
    return true;
}

// Дополнительная функция поиска: выводим все записи с заданной фамилией.
bool searchBySurname(const char* fileName)
{
    FILE* input = fopen(fileName, "rb");
    if (input == nullptr)
    {
        cout << "Ошибка: файл для поиска не открыт." << endl;
        return false;
    }

    string surname;
    cout << "\nВведите фамилию для поиска: ";
    getline(cin, surname);

    Owner owner{};
    int found = 0;
    ReadResult status;
    while ((status = readRecord(input, owner)) == ReadResult::Success)
    {
        if (surname == owner.surname)
        {
            ++found;
            cout << "Найдено: " << owner.surname << ' ' << owner.name << ' '
                 << owner.patronymic << ", автомобиль " << owner.carNumber
                 << ", телефон " << owner.phone << ", техпаспорт "
                 << owner.passportNumber << "." << endl;
        }
    }
    fclose(input);
    if (status == ReadResult::Error)
    {
        cout << "Ошибка чтения файла во время поиска." << endl;
        return false;
    }

    if (found == 0)
        cout << "Совпадения не найдены." << endl;
    else
        cout << "Поиск завершён. Найдено записей: " << found << "." << endl;
    return true;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    const char* fileName = "owners.dat";
    const char* temporaryName = "owners.tmp";

    cout << "Лабораторная работа № 8. Блоковый ввод-вывод." << endl;
    cout << "Вариант 16: картотека владельцев автомобилей." << endl;
    cout << "Файл owners.dat будет создан в текущем каталоге программы." << endl;

    if (!createFile(fileName) || !printFile(fileName, "Исходный файл"))
        return 1;
    if (!deleteByCarNumber(fileName, temporaryName)
        || !printFile(fileName, "Файл после удаления"))
        return 1;
    if (!insertTwoBeforeSurname(fileName, temporaryName)
        || !printFile(fileName, "Файл после добавления двух элементов"))
        return 1;
    if (!searchBySurname(fileName))
        return 1;

    cout << "\nВсе операции с двоичным файлом завершены." << endl;
    return 0;
}
