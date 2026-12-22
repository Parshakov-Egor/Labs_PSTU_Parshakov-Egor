#include <clocale>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

int boardSize = 8;
vector<int> queenColumn;
int solutionCount = 0;
bool traceEnabled = false;

void printBoard()
{
    for (int row = 0; row < boardSize; ++row)
    {
        for (int column = 0; column < boardSize; ++column)
            cout << (queenColumn[row] == column ? " Ф " : " . ");
        cout << '\n';
    }
}

bool isSafe(int row, int column)
{
    for (int previous = 0; previous < row; ++previous)
    {
        if (queenColumn[previous] == column
            || abs(queenColumn[previous] - column) == row - previous)
            return false;
    }
    return true;
}

void solve(int row)
{
    if (row == boardSize)
    {
        ++solutionCount;
        cout << "Найдено решение № " << solutionCount << '\n';
        if (solutionCount <= 3)
            printBoard();
        return;
    }

    for (int column = 0; column < boardSize; ++column)
    {
        if (traceEnabled)
            cout << "Проверка: строка " << row + 1 << ", столбец " << column + 1 << '\n';
        if (isSafe(row, column))
        {
            queenColumn[row] = column;
            if (traceEnabled)
                cout << "Ферзь поставлен; переход к строке " << row + 2 << '\n';
            solve(row + 1);
            queenColumn[row] = -1;
            if (traceEnabled)
                cout << "Возврат: ферзь снят со строки " << row + 1 << '\n';
        }
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    cout << "Задача о N ферзях\n";
    cout << "Введите размер доски N (1 <= N <= 12): ";
    cin >> boardSize;
    if (!cin || boardSize < 1 || boardSize > 12)
    {
        cout << "Ошибка: N должно быть от 1 до 12.\n";
        return 0;
    }
    cout << "Включить подробную трассировку? 1 — да, 0 — нет: ";
    int traceChoice;
    cin >> traceChoice;
    traceEnabled = traceChoice == 1;
    queenColumn.assign(boardSize, -1);

    solve(0);
    cout << "Всего решений: " << solutionCount << '\n';
    cout << "Полностью показаны не более первых трёх расстановок.\n";
    if (boardSize == 8)
    {
        if (solutionCount == 92)
            cout << "Контроль пройден: для N = 8 существует 92 решения.\n";
        else
            cout << "Ошибка: ожидалось 92 решения.\n";
    }
    return 0;
}
