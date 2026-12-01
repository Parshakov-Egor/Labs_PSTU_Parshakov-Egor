// Лабораторная работа № 9, вариант 16.
// Тема: строковый ввод-вывод.
// Из текстового файла F1 выбираются строки, расположенные в заданном
// диапазоне номеров, начинающиеся латинской буквой A и заканчивающиеся C.

#include <clocale>  // Русская локаль для сообщений
#include <fstream>   // Работа с текстовыми файлами
#include <iostream>  // Диалог с пользователем
#include <limits>    // Очистка входного буфера
#include <sstream>   // Разбиение первой строки F2 на слова
#include <string>    // Хранение строк произвольной длины
#include <cstdio>    // Удаление некорректно сформированного результата

using namespace std;

// Создаём исходный текстовый файл. Пустые строки тоже разрешены:
// они сохраняются в F1, но не могут удовлетворять условию отбора.
bool createF1(const char* fileName, int& lineCount)
{
    ofstream output(fileName);
    if (!output)
    {
        cout << "Ошибка: не удалось создать файл " << fileName << "." << endl;
        return false;
    }

    cout << "Введите количество строк F1 (не менее 10): ";
    cin >> lineCount;
    if (!cin || lineCount < 10)
    {
        cout << "Ошибка: требуется целое число не меньше 10." << endl;
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Введите " << lineCount << " строк. "
         << "Для отбора используйте латинские A в начале и C в конце." << endl;
    for (int i = 0; i < lineCount; ++i)
    {
        cout << "Строка № " << i + 1 << ": ";
        string line;
        getline(cin, line);
        if (!cin || !(output << line << '\n'))
        {
            cout << "Ошибка при чтении или записи строки № " << i + 1 << "." << endl;
            return false;
        }
        cout << "Строка № " << i + 1 << " сохранена, длина: "
             << line.size() << " символов." << endl;
    }

    output.close();
    if (!output)
    {
        cout << "Ошибка: файл F1 не удалось корректно закрыть." << endl;
        return false;
    }
    cout << "Файл F1 успешно сформирован." << endl;
    return true;
}

// Общая функция печати текстового файла с номерами строк.
// Она используется и для исходного, и для результирующего файла.
bool printTextFile(const char* fileName, const char* heading)
{
    ifstream input(fileName);
    if (!input)
    {
        cout << "Ошибка: не удалось открыть " << fileName << " для печати." << endl;
        return false;
    }

    cout << "\n===== " << heading << " =====" << endl;
    string line;
    int count = 0;
    while (getline(input, line))
    {
        ++count;
        cout << count << ": " << line << endl;
    }
    if (!input.eof())
    {
        cout << "Ошибка чтения файла " << fileName << "." << endl;
        return false;
    }
    if (count == 0)
        cout << "Файл пуст." << endl;
    else
        cout << "Всего строк: " << count << "." << endl;
    return true;
}

// Копируем только подходящие строки. Номера N1 и N2 соответствуют
// обычной нумерации с единицы и включаются в проверяемый диапазон.
bool copySelectedLines(const char* sourceName, const char* resultName,
                       int n1, int n2, int sourceLineCount)
{
    if (n1 < 1 || n2 < n1 || n2 > sourceLineCount)
    {
        cout << "Ошибка: должно выполняться 1 <= N1 <= N2 <= "
             << sourceLineCount << "." << endl;
        return false;
    }

    ifstream input(sourceName);
    ofstream output(resultName);
    if (!input || !output)
    {
        cout << "Ошибка: не удалось открыть F1 или F2." << endl;
        return false;
    }

    string line;
    int currentNumber = 0;
    int copied = 0;
    while (getline(input, line))
    {
        ++currentNumber;
        cout << "Проверяется строка № " << currentNumber << ": ";

        // front() и back() нельзя вызывать у пустой строки,
        // поэтому !line.empty() стоит первым в логическом выражении.
        bool inRange = currentNumber >= n1 && currentNumber <= n2;
        bool matches = !line.empty() && line.front() == 'A' && line.back() == 'C';
        if (inRange && matches)
        {
            output << line << '\n';
            if (!output)
            {
                cout << "\nОшибка записи в F2." << endl;
                return false;
            }
            ++copied;
            cout << "условие выполнено, строка скопирована." << endl;
        }
        else
        {
            cout << "строка пропущена";
            if (!inRange)
                cout << " (вне диапазона N1–N2)";
            else if (line.empty())
                cout << " (пустая строка)";
            else
                cout << " (не начинается на A или не заканчивается на C)";
            cout << "." << endl;
        }
    }

    if (!input.eof())
    {
        cout << "Ошибка: чтение F1 завершилось аварийно." << endl;
        return false;
    }
    output.close();
    if (!output)
    {
        cout << "Ошибка: не удалось закрыть F2 после записи." << endl;
        return false;
    }

    cout << "\nКопирование завершено. В F2 записано строк: " << copied << "." << endl;
    return true;
}

// Подсчитываем слова именно в первой строке F2. operator>> для string
// читает очередное слово до пробела, поэтому подходит для любых разделителей
// из нескольких подряд идущих пробелов.
bool countWordsInFirstLine(const char* fileName)
{
    ifstream input(fileName);
    if (!input)
    {
        cout << "Ошибка: F2 не открывается для подсчёта слов." << endl;
        return false;
    }

    string firstLine;
    if (!getline(input, firstLine))
    {
        if (input.eof())
            cout << "В F2 нет строк: количество слов в первой строке равно 0." << endl;
        else
            cout << "Ошибка чтения первой строки F2." << endl;
        return input.eof();
    }

    istringstream words(firstLine);
    string word;
    int count = 0;
    cout << "\nПервая строка F2: \"" << firstLine << "\"" << endl;
    cout << "Слова первой строки:" << endl;
    while (words >> word)
    {
        ++count;
        cout << count << ") " << word << endl;
    }
    cout << "Количество слов в первой строке F2: " << count << "." << endl;
    return true;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    const char* firstFile = "F1.txt";
    const char* secondFile = "F2.txt";
    int lineCount = 0;

    cout << "Лабораторная работа № 9. Строковый ввод-вывод." << endl;
    cout << "Вариант 16: отбор строк A...C в диапазоне N1–N2." << endl;
    cout << "Файлы F1.txt и F2.txt создаются в текущем каталоге программы." << endl;

    if (!createF1(firstFile, lineCount)
        || !printTextFile(firstFile, "Содержимое F1"))
        return 1;

    int n1, n2;
    cout << "\nВведите номера N1 и N2 через пробел: ";
    cin >> n1 >> n2;
    if (!cin)
    {
        cout << "Ошибка: N1 и N2 должны быть целыми числами." << endl;
        return 1;
    }

    if (!copySelectedLines(firstFile, secondFile, n1, n2, lineCount)
        || !printTextFile(secondFile, "Содержимое F2")
        || !countWordsInFirstLine(secondFile))
        return 1;

    cout << "\nВсе операции с текстовыми файлами успешно завершены." << endl;
    return 0;
}
