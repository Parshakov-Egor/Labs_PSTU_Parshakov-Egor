// Дополнительное задание 10.
// Ханойская башня: перенести пять колец с первого стержня на третий.
// Больший диск нельзя класть на меньший, за один ход переносится один диск.

#include <iostream>
#include <clocale>
#include <string>

using namespace std;

const int DISKS = 5;

// Счётчик является глобальным, чтобы рекурсивные вызовы использовали
// одно общее количество уже выполненных перемещений.
int moveCount = 0;

// Состояние стержней:
//   rod[r][i] — диск на позиции i стержня r (снизу вверх);
//   rodSize[r] — сколько дисков сейчас на стержне r.
int rod[3][DISKS];
int rodSize[3];

// Инициализация: все диски на первом стержне, снизу вверх 5,4,3,2,1.
void initRods()
{
    for (int r = 0; r < 3; ++r) rodSize[r] = 0;
    for (int d = DISKS; d >= 1; --d)
        rod[0][rodSize[0]++] = d;
}

// Отрисовка текущего состояния стержней в виде ASCII-картинки.
// Диск k рисуется строкой из (2*k - 1) символов '=' — чем больше диск,
// тем он шире. Основание — горизонтальная черта, стержни — вертикальная '|'.
void printState()
{
    const int width = 2 * DISKS - 1;            // ширина одной колонки
    const int totalWidth = width * 3 + 4;       // 3 колонки + 2 промежутка по 2

    cout << "  " << string(totalWidth, '-') << endl;

    // Сверху вниз: level = DISKS-1 (верх) ... 0 (низ).
    for (int level = DISKS - 1; level >= 0; --level)
    {
        cout << "  ";
        for (int r = 0; r < 3; ++r)
        {
            int disk = (level < rodSize[r]) ? rod[r][level] : 0;
            if (disk == 0)
            {
                // Пустая клетка — рисуем только стержень.
                cout << string(DISKS - 1, ' ') << "|" << string(DISKS - 1, ' ');
            }
            else
            {
                int len = 2 * disk - 1;
                int leftPad  = (width - len) / 2;
                int rightPad = width - len - leftPad;
                cout << string(leftPad, ' ')
                     << string(len, '=')
                     << string(rightPad, ' ');
            }
            if (r < 2) cout << "  ";
        }
        cout << endl;
    }

    cout << "  " << string(totalWidth, '-') << endl;

    // Подписи под стержнями.
    cout << "  ";
    for (int r = 0; r < 3; ++r)
    {
        cout << string(DISKS - 1, ' ') << (r + 1) << string(DISKS - 1, ' ');
        if (r < 2) cout << "  ";
    }
    cout << endl << endl;
}

// Функция выполняет один ход: обновляет состояние и выводит его.
void moveDisk(int disk, int from, int to)
{
    ++moveCount;
    cout << "Ход " << moveCount << ": диск " << disk
         << " переносится со стержня " << from
         << " на стержень " << to << "." << endl;

    // Снимаем верхний диск с исходного и кладём на конечный.
    int f = from - 1, t = to - 1;
    int topDisk = rod[f][--rodSize[f]];
    rod[t][rodSize[t]++] = topDisk;

    printState();
}

// Рекурсивный алгоритм.
// count — сколько верхних дисков нужно перенести;
// from — исходный стержень, to — конечный, auxiliary — вспомогательный.
void solveHanoi(int count, int from, int to, int auxiliary)
{
    if (count == 1)
    {
        moveDisk(1, from, to);
        return;
    }

    // 1) перенести count-1 верхних дисков на вспомогательный стержень;
    // 2) перенести самый большой (count-й) диск на конечный;
    // 3) вернуть count-1 диск поверх него.
    solveHanoi(count - 1, from, auxiliary, to);
    moveDisk(count, from, to);
    solveHanoi(count - 1, auxiliary, to, from);
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Решение задачи «Ханойская башня»." << endl;
    cout << "Количество дисков: " << DISKS << "." << endl;
    cout << "Начальный стержень: 1, конечный: 3, вспомогательный: 2." << endl;
    cout << "Ниже показаны все перемещения и состояние стержней после каждого.\n" << endl;

    initRods();
    cout << "Начальное состояние:" << endl;
    printState();

    solveHanoi(DISKS, 1, 3, 2);

    // Для n дисков минимальное число ходов равно 2^n - 1.
    int expectedMoves = (1 << DISKS) - 1;

    cout << "Перенос башни завершён." << endl;
    cout << "Выполнено ходов: " << moveCount << "." << endl;
    cout << "Теоретический минимум: " << expectedMoves << "." << endl;

    if (moveCount == expectedMoves)
        cout << "Проверка пройдена: получен минимальный алгоритм." << endl;
    else
        cout << "Ошибка: количество ходов не совпадает с минимальным." << endl;

    return 0;
}
