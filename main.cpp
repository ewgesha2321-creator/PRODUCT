#include "menu.h"
#include "io.h"
#include "file_operations.h"
#include <Windows.h>
#include <clocale>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    Goods* catalog = nullptr;
    int capacity = 0;
    int count = 0;

    chooseFileMode();
    menu(catalog, capacity, count);

    delete[] catalog;
    return 0;
}