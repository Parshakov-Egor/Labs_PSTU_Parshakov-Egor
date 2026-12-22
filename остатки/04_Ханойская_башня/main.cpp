#include <clocale>
#include <iostream>
#include <vector>

using namespace std;

int diskCount = 0;
vector<vector<int>> rods(3);
long long moveCount = 0;

void printState()
{
    // Каждый стержень печатается снизу вверх, поэтому порядок дисков виден полностью.
    cout << "+-------------------------------+\n";
    for (int rod = 0; rod < 3; ++rod)
    {
        cout << "Стержень " << rod + 1 << " (снизу вверх): ";
        for (size_t index = 0; index < rods[rod].size(); ++index)
            cout << rods[rod][index] << ' ';
        cout << '\n';
    }
    cout << "+-------------------------------+\n";
}

void moveDisk(int from, int to)
{
    const int disk = rods[from - 1].back();
    rods[from - 1].pop_back();
    rods[to - 1].push_back(disk);
    ++moveCount;
    cout << "Ход " << moveCount << ": диск " << disk
         << " со стержня " << from << " на стержень " << to << '\n';
    printState();
}

void solveHanoi(int count, int from, int to, int auxiliary)
{
    if (count == 1)
    {
        moveDisk(from, to);
        return;
    }
    solveHanoi(count - 1, from, auxiliary, to);
    moveDisk(from, to);
    solveHanoi(count - 1, auxiliary, to, from);
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    cout << "Ханойская башня\n";
    cout << "Введите количество дисков N (N >= 1, N <= 10): ";
    cin >> diskCount;
    while (!cin || diskCount < 1 || diskCount > 10)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка: требуется N >= 1 и N <= 10. Повторите ввод: ";
        cin >> diskCount;
        if (cin.eof())
            return 1;
    }

    for (int disk = diskCount; disk >= 1; --disk)
        rods[0].push_back(disk);
    cout << "Начальное состояние:\n";
    printState();
    solveHanoi(diskCount, 1, 3, 2);

    const long long expectedMoves = (1LL << diskCount) - 1;
    cout << "Выполнено ходов: " << moveCount << '\n';
    cout << "Теоретический минимум: " << expectedMoves << '\n';
    if (moveCount == expectedMoves)
        cout << "Проверка пройдена: достигнут минимум 2^N - 1.\n";
    else
        cout << "Ошибка: количество ходов не совпадает с минимумом.\n";
    return 0;
}
