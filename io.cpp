#include "io.h"
#include <iostream>
#include <cstring>
#include <limits>
#include <cerrno>
#include <climits>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <Windows.h>

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

void clearScreen() {
    system("cls");
}

bool fileExists(const char* filename) {
    ifstream file(filename);
    return file.good();
}

bool confirmAction(const char* actionName) {
    char choice[10];
    while (true) {
        cout << "\nВы уверены, что хотите " << actionName << "? (y/n): ";
        cin.getline(choice, 10);

        if (strlen(choice) == 1 && (choice[0] == 'y' || choice[0] == 'Y')) {
            return true;
        }
        else if (strlen(choice) == 1 && (choice[0] == 'n' || choice[0] == 'N')) {
            cout << "Действие отменено." << endl;
            return false;
        }
        else {
            cout << "Ошибка: введите 'y' для подтверждения или 'n' для отмены!" << endl;
        }
    }
}

bool isNumber(const char* str, bool isInteger) {
    if (str == nullptr || strlen(str) == 0) return false;
    int dots = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '.') {
            if (isInteger) return false;
            dots++;
            if (dots > 1) return false;
        }
        else if (str[i] < '0' || str[i] > '9') {
            return false;
        }
    }
    return true;
}

bool hasLeadingZero(const char* str) {
    if (str == nullptr || strlen(str) == 0) return false;
    return (strlen(str) > 1 && str[0] == '0');
}

int getValidInt(const char* prompt, bool allowZero, int minValue) {
    char buffer[100];
    int value;
    char* endptr;
    while (true) {
        cout << prompt;
        cin.clear();
        if (!cin.getline(buffer, 100)) {
            cout << "Ошибка: критическая ошибка ввода! Попробуйте снова." << endl;
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            continue;
        }
        if (strlen(buffer) == 0) {
            cout << "Ошибка: ввод не может быть пустым!" << endl;
            continue;
        }
        if (strlen(buffer) >= 100) {
            cout << "Ошибка: ввод слишком длинный!" << endl;
            continue;
        }
        if (strlen(buffer) > 10) {
            cout << "Ошибка: число слишком длинное! Максимум 10 цифр." << endl;
            continue;
        }
        bool validChars = true;
        for (size_t i = 0; i < strlen(buffer); i++) {
            if (buffer[i] < '0' || buffer[i] > '9') {
                validChars = false;
                break;
            }
        }
        if (!validChars) {
            cout << "Ошибка: введите целое число (только цифры)!" << endl;
            continue;
        }
        if (hasLeadingZero(buffer)) {
            cout << "Ошибка: число не может начинаться с нуля!" << endl;
            continue;
        }
        errno = 0;
        long long temp = strtoll(buffer, &endptr, 10);
        if (errno == ERANGE) {
            cout << "Ошибка: число слишком большое! Максимальное значение: " << INT_MAX << endl;
            continue;
        }
        if (*endptr != '\0') {
            cout << "Ошибка: некорректный ввод!" << endl;
            continue;
        }
        if (temp > INT_MAX || temp < INT_MIN) {
            cout << "Ошибка: число слишком большое! Максимальное значение: " << INT_MAX << endl;
            continue;
        }
        value = static_cast<int>(temp);
        if (value < 0) {
            cout << "Ошибка: число не может быть отрицательным!" << endl;
            continue;
        }
        if (!allowZero && value == 0) {
            cout << "Ошибка: значение не может быть нулевым!" << endl;
            continue;
        }
        if (value < minValue) {
            cout << "Ошибка: значение должно быть не меньше " << minValue << "!" << endl;
            continue;
        }
        return value;
    }
}

int getValidIntWithExit(const char* prompt, bool allowZero, int minValue) {
    char buffer[100];
    int value;
    char* endptr;
    while (true) {
        cout << prompt;
        cin.clear();
        if (!cin.getline(buffer, 100)) {
            cout << "Ошибка: критическая ошибка ввода! Попробуйте снова." << endl;
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            continue;
        }

        if (strlen(buffer) == 0) {
            cout << "Возврат в меню." << endl;
            return -1;
        }

        if (strlen(buffer) >= 100) {
            cout << "Ошибка: ввод слишком длинный!" << endl;
            continue;
        }
        if (strlen(buffer) > 10) {
            cout << "Ошибка: число слишком длинное! Максимум 10 цифр." << endl;
            continue;
        }
        bool validChars = true;
        for (size_t i = 0; i < strlen(buffer); i++) {
            if (buffer[i] < '0' || buffer[i] > '9') {
                validChars = false;
                break;
            }
        }
        if (!validChars) {
            cout << "Ошибка: введите целое число (только цифры)!" << endl;
            continue;
        }
        if (hasLeadingZero(buffer)) {
            cout << "Ошибка: число не может начинаться с нуля!" << endl;
            continue;
        }
        errno = 0;
        long long temp = strtoll(buffer, &endptr, 10);
        if (errno == ERANGE) {
            cout << "Ошибка: число слишком большое! Максимальное значение: " << INT_MAX << endl;
            continue;
        }
        if (*endptr != '\0') {
            cout << "Ошибка: некорректный ввод!" << endl;
            continue;
        }
        if (temp > INT_MAX || temp < INT_MIN) {
            cout << "Ошибка: число слишком большое! Максимальное значение: " << INT_MAX << endl;
            continue;
        }
        value = static_cast<int>(temp);
        if (value < 0) {
            cout << "Ошибка: число не может быть отрицательным!" << endl;
            continue;
        }
        if (!allowZero && value == 0) {
            cout << "Ошибка: значение не может быть нулевым!" << endl;
            continue;
        }
        if (value < minValue) {
            cout << "Ошибка: значение должно быть не меньше " << minValue << "!" << endl;
            continue;
        }
        return value;
    }
}

double getValidDouble(const char* prompt, bool allowZero) {
    char buffer[100];
    double value;
    char* endptr;
    while (true) {
        cout << prompt;
        cin.clear();
        if (!cin.getline(buffer, 100)) {
            cout << "Ошибка: критическая ошибка ввода! Попробуйте снова." << endl;
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            continue;
        }
        if (strlen(buffer) == 0) {
            cout << "Ошибка: ввод не может быть пустым!" << endl;
            continue;
        }
        if (strlen(buffer) >= 100) {
            cout << "Ошибка: ввод слишком длинный!" << endl;
            continue;
        }
        int dotCount = 0;
        bool validChars = true;
        bool hasDigit = false;
        for (size_t i = 0; i < strlen(buffer); i++) {
            if (buffer[i] == '.') {
                dotCount++;
                if (dotCount > 1) {
                    validChars = false;
                    break;
                }
            }
            else if (buffer[i] >= '0' && buffer[i] <= '9') {
                hasDigit = true;
            }
            else {
                validChars = false;
                break;
            }
        }
        if (!validChars) {
            cout << "Ошибка: введите число (только цифры и одна точка)!" << endl;
            continue;
        }
        if (!hasDigit) {
            cout << "Ошибка: число должно содержать хотя бы одну цифру!" << endl;
            continue;
        }
        if (buffer[0] == '.') {
            cout << "Ошибка: число не может начинаться с точки!" << endl;
            continue;
        }
        if (buffer[strlen(buffer) - 1] == '.') {
            cout << "Ошибка: число не может заканчиваться точкой!" << endl;
            continue;
        }
        char* dotPos = strchr(buffer, '.');
        if (dotPos != nullptr) {
            int intPartLen = dotPos - buffer;
            if (intPartLen > 0) {
                if (intPartLen > 1 && buffer[0] == '0') {
                    cout << "Ошибка: целая часть числа не может начинаться с нуля (кроме числа 0)!" << endl;
                    continue;
                }
            }
        }
        else {
            if (strlen(buffer) > 1 && buffer[0] == '0') {
                cout << "Ошибка: число не может начинаться с нуля (кроме числа 0)!" << endl;
                continue;
            }
        }
        errno = 0;
        value = strtod(buffer, &endptr);
        if (errno == ERANGE) {
            cout << "Ошибка: число слишком большое или слишком маленькое!" << endl;
            continue;
        }
        if (value < 0) {
            cout << "Ошибка: число не может быть отрицательным!" << endl;
            continue;
        }
        if (!allowZero && value == 0) {
            cout << "Ошибка: значение не может быть нулевым!" << endl;
            continue;
        }
        if (value > 1000000000) {
            cout << "Ошибка: цена слишком большая! Максимум 1 млрд." << endl;
            continue;
        }
        return value;
    }
}

void getValidString(const char* prompt, char* dest, int maxLen) {
    while (true) {
        cout << prompt;
        if (!cin.getline(dest, maxLen)) {
            if (cin.eof()) {
                cout << "Ошибка: непредвиденный конец ввода!" << endl;
                exit(1);
            }
            cout << "Ошибка: строка слишком длинная! Максимум " << maxLen - 1 << " символов." << endl;
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            continue;
        }
        if (dest[0] == '\0') {
            cout << "Ошибка: название не может быть пустым!" << endl;
            continue;
        }
        bool validString = false;
        for (int i = 0; dest[i] != '\0'; i++) {
            if (dest[i] != ' ') {
                validString = true;
                break;
            }
        }
        if (!validString) {
            cout << "Ошибка: название не может состоять только из пробелов!" << endl;
            continue;
        }
        break;
    }
}

bool getFilenameWithExit(char* dest, int maxLen, const char* prompt) {
    cout << prompt;
    if (!cin.getline(dest, maxLen)) {
        cout << "Ошибка: критическая ошибка ввода!" << endl;
        return false;
    }

    if (dest[0] == '\0') {
        cout << "Возврат в меню." << endl;
        return false;
    }

    return true;
}

bool isValidDate(int day, int month, int year) {
    if (year < 2000 || year > 2026) {
        cout << "Ошибка: год должен быть от 2000 до 2026!" << endl;
        return false;
    }
    if (month < 1 || month > 12) {
        cout << "Ошибка: месяц должен быть от 1 до 12!" << endl;
        return false;
    }
    int daysInMonth;
    switch (month) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        daysInMonth = 31;
        break;
    case 4: case 6: case 9: case 11:
        daysInMonth = 30;
        break;
    case 2:
        if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
            daysInMonth = 29;
        else
            daysInMonth = 28;
        break;
    }
    if (day < 1 || day > daysInMonth) {
        cout << "Ошибка: для " << month << " месяца " << year << " года день должен быть от 1 до " << daysInMonth << "!" << endl;
        return false;
    }
    return true;
}

void getValidDate(int* day, int* month, int* year, const char* prompt) {
    cout << prompt << endl;
    while (true) {
        *year = getValidInt("  Введите год (2000-2026): ", true, 2000);
        if (*year > 2026) {
            cout << "Ошибка: год должен быть не больше 2026!" << endl;
            continue;
        }
        *month = getValidInt("  Введите месяц (1-12): ", true, 1);
        *day = getValidInt("  Введите день: ", true, 1);
        if (isValidDate(*day, *month, *year)) {
            break;
        }
    }
}

bool getValidDateWithExit(int* day, int* month, int* year, const char* prompt) {
    cout << prompt << endl;
    while (true) {
        int y = getValidIntWithExit("  Введите год (2000-2026): ", true, 2000);
        if (y == -1) return false;
        *year = y;

        if (*year > 2026) {
            cout << "Ошибка: год должен быть не больше 2026!" << endl;
            continue;
        }

        *month = getValidInt("  Введите месяц (1-12): ", true, 1);
        *day = getValidInt("  Введите день: ", true, 1);
        if (isValidDate(*day, *month, *year)) {
            break;
        }
    }
    return true;
}

void inputGoods(Goods* item) {
    cout << "\n--- Ввод данных о товаре ---" << endl;
    getValidString("Введите наименование товара: ", item->name, 100);
    item->quantity = getValidInt("Введите количество единиц: ", false, 1);
    item->price = getValidDouble("Введите цену единицы (в рублях): ", false);
    getValidDate(&item->day, &item->month, &item->year, "Введите дату поступления на склад:");
    cout << "Товар \"" << item->name << "\" успешно добавлен!" << endl;
}

bool inputGoodsNameWithExit(char* dest, int maxLen) {
    cout << "Введите наименование товара (или нажмите Enter для выхода в меню): ";

    if (!cin.getline(dest, maxLen)) {
        cout << "Ошибка: критическая ошибка ввода!" << endl;
        return false;
    }

    if (dest[0] == '\0') {
        cout << "Возврат в меню." << endl;
        return false;
    }

    bool validString = false;
    for (int i = 0; dest[i] != '\0'; i++) {
        if (dest[i] != ' ') {
            validString = true;
            break;
        }
    }

    if (!validString) {
        cout << "Ошибка: название не может состоять только из пробелов!" << endl;
        return false;
    }

    return true;
}

bool inputGoodsWithExit(Goods* item) {
    cout << "\n--- Ввод данных о товаре ---" << endl;

    if (!inputGoodsNameWithExit(item->name, 100)) {
        return false;
    }

    item->quantity = getValidInt("Введите количество единиц: ", false, 1);
    item->price = getValidDouble("Введите цену единицы (в рублях): ", false);
    getValidDate(&item->day, &item->month, &item->year, "Введите дату поступления на склад:");

    cout << "Товар \"" << item->name << "\" успешно добавлен!" << endl;
    return true;
}

void truncateString(const char* source, char* dest, int maxLen) {
    int len = static_cast<int>(strlen(source));
    if (len <= maxLen) {
        strcpy_s(dest, maxLen + 1, source);  
    }
    else {
        strncpy_s(dest, maxLen + 1, source, maxLen - 3);  
        dest[maxLen - 3] = '.';
        dest[maxLen - 2] = '.';
        dest[maxLen - 1] = '.';
        dest[maxLen] = '\0';
    }
}

void printGoodsVerbose(const Goods* item) {
    double roundedPrice = round(item->price * 100) / 100;
    double totalCost = item->quantity * roundedPrice;
    double roundedTotal = round(totalCost * 100) / 100;
    cout << "----------------------------------------" << endl;
    cout << "Наименование: " << item->name << endl;
    cout << "Количество: " << item->quantity << " шт." << endl;
    cout << "Цена за ед.: " << fixed << setprecision(2) << roundedPrice << " руб." << endl;
    cout << "Общая стоимость: " << fixed << setprecision(2) << roundedTotal << " руб." << endl;
    cout << "Дата поступления: " << item->day << "." << item->month << "." << item->year << endl;
    cout << "----------------------------------------" << endl;
}

void printGoodsTable(const Goods* item) {
    char dateStr[20];
    sprintf_s(dateStr, "%02d.%02d.%04d", item->day, item->month, item->year);
    char truncatedName[24];
    truncateString(item->name, truncatedName, 20);
    double roundedPrice = round(item->price * 100) / 100;
    double totalCost = item->quantity * roundedPrice;
    double roundedTotal = round(totalCost * 100) / 100;
    cout << "| " << left;
    cout.width(20);
    cout << truncatedName << " | ";
    cout.width(8);
    cout << item->quantity << " | ";
    cout.width(15);
    cout << fixed << setprecision(2) << roundedPrice << " | ";
    cout.width(22);
    cout << fixed << setprecision(2) << roundedTotal << " | ";
    cout.width(12);
    cout << dateStr << " |" << endl;
}

void printTableHeader() {
    cout << "+" << string(22, '-') << "+" << string(10, '-') << "+"
        << string(17, '-') << "+" << string(24, '-') << "+"
        << string(14, '-') << "+" << endl;
    cout << "| " << left;
    cout.width(20);
    cout << "Наименование" << " | ";
    cout.width(8);
    cout << "Кол-во" << " | ";
    cout.width(15);
    cout << "Цена (руб)" << " | ";
    cout.width(22);
    cout << "Общ. стоимость" << " | ";
    cout.width(12);
    cout << "Дата поступ." << " |" << endl;
    cout << "+" << string(22, '-') << "+" << string(10, '-') << "+"
        << string(17, '-') << "+" << string(24, '-') << "+"
        << string(14, '-') << "+" << endl;
}

void printTableSeparator() {
    cout << "+" << string(22, '-') << "+" << string(10, '-') << "+"
        << string(17, '-') << "+" << string(24, '-') << "+"
        << string(14, '-') << "+" << endl;
}

int daysSinceArrival(const Goods* item, int currentDay, int currentMonth, int currentYear) {
    const int daysInMonth = 30;
    int itemTotalDays = item->year * 365 + (item->month - 1) * daysInMonth + item->day;
    int currentTotalDays = currentYear * 365 + (currentMonth - 1) * daysInMonth + currentDay;
    return currentTotalDays - itemTotalDays;
}

void copyGoodsArray(Goods* dest, const Goods* src, int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void processFourthPoint(Goods* catalog, int count) {
    clearScreen();
    if (count == 0) {
        cout << "Каталог пуст. Сначала добавьте товары." << endl;
        cout << "\nНажмите Enter для продолжения...";
        cin.get();
        return;
    }
    int currentDay, currentMonth, currentYear;
    cout << "\n--- Для анализа срока хранения введите текущую дату ---" << endl;

    if (!getValidDateWithExit(&currentDay, &currentMonth, &currentYear, "Введите текущую дату:")) {
        return;
    }

    int* indices = new int[count];
    int foundCount = 0;
    for (int i = 0; i < count; i++) {
        double totalCost = catalog[i].quantity * catalog[i].price;
        int days = daysSinceArrival(&catalog[i], currentDay, currentMonth, currentYear);
        if (totalCost > 1000000.0 && days > 30) {
            indices[foundCount] = i;
            foundCount++;
        }
    }
    clearScreen();
    if (foundCount == 0) {
        cout << "Товаров, соответствующих условию, не найдено." << endl;
    }
    else {
        Goods* filteredGoods = new Goods[foundCount];
        for (int i = 0; i < foundCount; i++) {
            filteredGoods[i] = catalog[indices[i]];
        }

        for (int i = 0; i < foundCount - 1; i++) {
            for (int j = i + 1; j < foundCount; j++) {
                if (strcmp(filteredGoods[i].name, filteredGoods[j].name) > 0) {
                    Goods temp = filteredGoods[i];
                    filteredGoods[i] = filteredGoods[j];
                    filteredGoods[j] = temp;
                }
            }
        }

        cout << "\n--- Товары стоимостью > 1 млн. руб. и сроком хранения > 1 мес. ---" << endl;
        cout << "(отсортировано в алфавитном порядке)" << endl;
        printTableHeader();
        for (int i = 0; i < foundCount; i++) {
            printGoodsTable(&filteredGoods[i]);
        }
        printTableSeparator();
        delete[] filteredGoods;
    }
    delete[] indices;
    cout << "\nНажмите Enter для продолжения...";
    cin.get();
}