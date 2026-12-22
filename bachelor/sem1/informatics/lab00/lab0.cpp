#include <clocale>
#include <iostream>

int main()
{
    setlocale(LC_ALL, "Russian");
    std::cout << "Здравствуй, мир!" << std::endl;
    return 0;
}
