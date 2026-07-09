#include "search.h"
#include "io.h"
#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

void printTableHeaderWide() {
    cout << "+" << string(22, '-') << "+" << string(10, '-') << "+"
        << string(20, '-') << "+" << string(28, '-') << "+"
        << string(14, '-') << "+" << endl;
    cout << "| " << left;
    cout.width(20);
    cout << "Наименование" << " | ";
    cout.width(8);
    cout << "Кол-во" << " | ";
    cout.width(18);
    cout << "Цена (руб)" << " | ";
    cout.width(26);
    cout << "Общ. стоимость" << " | ";
    cout.width(12);
    cout << "Дата поступ." << " |" << endl;
    cout << "+" << string(22, '-') << "+" << string(10, '-') << "+"
        << string(20, '-') << "+" << string(28, '-') << "+"
        << string(14, '-') << "+" << endl;
}

void printTableSeparatorWide() {
    cout << "+" << string(22, '-') << "+" << string(10, '-') << "+"
        << string(20, '-') << "+" << string(28, '-') << "+"
        << string(14, '-') << "+" << endl;
}

void printGoodsTableWide(const Goods* item) {
    char dateStr[20];
    sprintf_s(dateStr, "%02d.%02d.%04d", item->day, item->month, item->year);

    char truncatedName[24];
    int len = static_cast<int>(strlen(item->name));
    if (len <= 20) {
        strcpy_s(truncatedName, sizeof(truncatedName), item->name);
    }
    else {
        strncpy_s(truncatedName, sizeof(truncatedName), item->name, 17);
        truncatedName[17] = '.';
        truncatedName[18] = '.';
        truncatedName[19] = '.';
        truncatedName[20] = '\0';
    }

    double roundedPrice = round(item->price * 100) / 100;
    double totalCost = item->quantity * roundedPrice;
    double roundedTotal = round(totalCost * 100) / 100;

    cout << "| " << left;
    cout.width(20);
    cout << truncatedName << " | ";
    cout.width(8);
    cout << item->quantity << " | ";
    cout.width(18);
    cout << fixed << setprecision(2) << roundedPrice << " | ";
    cout.width(26);
    cout << fixed << setprecision(2) << roundedTotal << " | ";
    cout.width(12);
    cout << dateStr << " |" << endl;
}

int strcasecmp_custom(const char* a, const char* b) {
    while (*a && *b) {
        char ca = tolower((unsigned char)*a);
        char cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

bool startsWithIgnoreCase(const char* str, const char* prefix) {
    while (*prefix) {
        if (tolower((unsigned char)*str) != tolower((unsigned char)*prefix)) {
            return false;
        }
        str++;
        prefix++;
    }
    return true;
}

bool containsIgnoreCase(const char* str, const char* substr) {
    if (*substr == '\0') return true;

    int strLen = static_cast<int>(strlen(str));
    int substrLen = static_cast<int>(strlen(substr));

    for (int i = 0; i <= strLen - substrLen; i++) {
        bool found = true;
        for (int j = 0; j < substrLen; j++) {
            if (tolower((unsigned char)str[i + j]) != tolower((unsigned char)substr[j])) {
                found = false;
                break;
            }
        }
        if (found) return true;
    }
    return false;
}

bool areGoodsIdentical(const Goods& a, const Goods& b) {
    if (strcmp(a.name, b.name) != 0) return false;
    if (a.quantity != b.quantity) return false;
    if (a.price != b.price) return false;
    if (a.day != b.day) return false;
    if (a.month != b.month) return false;
    if (a.year != b.year) return false;
    return true;
}

SearchResult linearSearchByQuantity(Goods* arr, int n, int searchQuantity) {
    SearchResult result;
    result.items = nullptr;
    result.count = 0;

    if (arr == nullptr || n <= 0) return result;

    Goods** temp = new Goods * [n];
    int foundCount = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i].quantity == searchQuantity) {
            temp[foundCount] = &arr[i];
            foundCount++;
        }
    }

    if (foundCount > 0) {
        result.items = new Goods * [foundCount];
        for (int i = 0; i < foundCount; i++) {
            result.items[i] = temp[i];
        }
        result.count = foundCount;
    }

    delete[] temp;
    return result;
}

SearchResult searchByNameStartsWith(Goods* arr, int n, const char* prefix) {
    SearchResult result;
    result.items = nullptr;
    result.count = 0;

    if (arr == nullptr || n <= 0 || prefix == nullptr || prefix[0] == '\0') {
        return result;
    }

    Goods** temp = new Goods * [n];
    int foundCount = 0;

    for (int i = 0; i < n; i++) {
        if (startsWithIgnoreCase(arr[i].name, prefix)) {
            temp[foundCount] = &arr[i];
            foundCount++;
        }
    }

    if (foundCount > 0) {
        result.items = new Goods * [foundCount];
        for (int i = 0; i < foundCount; i++) {
            result.items[i] = temp[i];
        }
        result.count = foundCount;
    }

    delete[] temp;
    return result;
}

SearchResult searchByNameContains(Goods* arr, int n, const char* substring) {
    SearchResult result;
    result.items = nullptr;
    result.count = 0;

    if (arr == nullptr || n <= 0 || substring == nullptr || substring[0] == '\0') {
        return result;
    }

    Goods** temp = new Goods * [n];
    int foundCount = 0;

    for (int i = 0; i < n; i++) {
        if (containsIgnoreCase(arr[i].name, substring)) {
            temp[foundCount] = &arr[i];
            foundCount++;
        }
    }

    if (foundCount > 0) {
        result.items = new Goods * [foundCount];
        for (int i = 0; i < foundCount; i++) {
            result.items[i] = temp[i];
        }
        result.count = foundCount;
    }

    delete[] temp;
    return result;
}

SearchResult searchByNameRange(Goods* arr, int n, char minChar, char maxChar, bool hasMin, bool hasMax) {
    SearchResult result;
    result.items = nullptr;
    result.count = 0;

    if (arr == nullptr || n <= 0) return result;

    if (hasMin && hasMax) {
        char lowerMinCheck = tolower((unsigned char)minChar);
        char lowerMaxCheck = tolower((unsigned char)maxChar);
        if (lowerMinCheck > lowerMaxCheck) {
            char temp = minChar;
            minChar = maxChar;
            maxChar = temp;
            cout << "Границы диапазона автоматически переставлены." << endl;
        }
    }

    char lowerMin = tolower((unsigned char)minChar);
    char lowerMax = tolower((unsigned char)maxChar);

    Goods** temp = new Goods * [n];
    int foundCount = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i].name[0] == '\0') continue;

        char firstChar = tolower((unsigned char)arr[i].name[0]);
        bool matches = true;

        if (hasMin && hasMax) {
            if (firstChar < lowerMin || firstChar > lowerMax) matches = false;
        }
        else if (hasMin && !hasMax) {
            if (firstChar < lowerMin) matches = false;
        }
        else if (!hasMin && hasMax) {
            if (firstChar > lowerMax) matches = false;
        }

        if (matches) {
            temp[foundCount] = &arr[i];
            foundCount++;
        }
    }

    if (foundCount > 0) {
        result.items = new Goods * [foundCount];
        for (int i = 0; i < foundCount; i++) {
            result.items[i] = temp[i];
        }
        result.count = foundCount;
    }

    delete[] temp;
    return result;
}

DuplicateResult findDuplicatesByName(Goods* arr, int n) {
    DuplicateResult result;
    result.groups = nullptr;
    result.groupCount = 0;

    if (arr == nullptr || n <= 1) return result;

    bool* processed = new bool[n];
    for (int i = 0; i < n; i++) {
        processed[i] = false;
    }

    DuplicateGroup* tempGroups = new DuplicateGroup[n];
    int tempGroupCount = 0;

    for (int i = 0; i < n; i++) {
        if (processed[i]) continue;

        int* indices = new int[n];
        int foundCount = 0;

        for (int j = i; j < n; j++) {
            if (strcasecmp_custom(arr[i].name, arr[j].name) == 0) {
                indices[foundCount] = j;
                foundCount++;
                processed[j] = true;
            }
        }

        if (foundCount > 1) {
            tempGroups[tempGroupCount].items = new Goods * [foundCount];
            tempGroups[tempGroupCount].count = foundCount;
            strcpy_s(tempGroups[tempGroupCount].name, sizeof(tempGroups[tempGroupCount].name), arr[i].name);

            for (int k = 0; k < foundCount; k++) {
                tempGroups[tempGroupCount].items[k] = &arr[indices[k]];
            }
            tempGroupCount++;
        }

        delete[] indices;
    }

    if (tempGroupCount > 0) {
        result.groups = new DuplicateGroup[tempGroupCount];
        result.groupCount = tempGroupCount;
        for (int i = 0; i < tempGroupCount; i++) {
            result.groups[i].count = tempGroups[i].count;
            result.groups[i].items = new Goods * [tempGroups[i].count];
            for (int j = 0; j < tempGroups[i].count; j++) {
                result.groups[i].items[j] = tempGroups[i].items[j];
            }
            strcpy_s(result.groups[i].name, sizeof(result.groups[i].name), tempGroups[i].name);
        }
    }

    for (int i = 0; i < tempGroupCount; i++) {
        delete[] tempGroups[i].items;
    }
    delete[] tempGroups;
    delete[] processed;

    return result;
}

void freeDuplicateResult(DuplicateResult& result) {
    if (result.groups != nullptr) {
        for (int i = 0; i < result.groupCount; i++) {
            if (result.groups[i].items != nullptr) {
                delete[] result.groups[i].items;
            }
        }
        delete[] result.groups;
        result.groups = nullptr;
    }
    result.groupCount = 0;
}

void printDuplicateResult(const DuplicateResult& result, int highlightGroupIndex) {
    cout << "\n=== НАЙДЕННЫЕ ДУБЛИКАТЫ ===" << endl;

    if (result.groupCount == 0 || result.groups == nullptr) {
        cout << "Дубликаты не найдены." << endl;
        return;
    }

    cout << "Найдено групп дубликатов: " << result.groupCount << endl;

    for (int g = 0; g < result.groupCount; g++) {
        if (highlightGroupIndex == g) {
            cout << "\n>>> ВЫБРАНА ГРУППА " << g + 1 << " <<<" << endl;
        }
        cout << "\n--- Группа " << g + 1 << ": \"" << result.groups[g].name << "\" ("
            << result.groups[g].count << " экземпляров) ---" << endl;
        printTableHeaderWide();
        for (int i = 0; i < result.groups[g].count; i++) {
            printGoodsTableWide(result.groups[g].items[i]);
        }
        printTableSeparatorWide();
    }
}

bool checkAllIdentical(DuplicateGroup& group) {
    if (group.count <= 1) return true;
    for (int i = 1; i < group.count; i++) {
        if (!areGoodsIdentical(*group.items[0], *group.items[i])) {
            return false;
        }
    }
    return true;
}

void processDuplicateResult(Goods*& catalog, int& count, DuplicateResult& result) {
    if (result.groupCount == 0 || result.groups == nullptr) {
        cout << "Нет дубликатов для обработки." << endl;
        return;
    }

    bool continueProcessing = true;

    while (continueProcessing) {
        clearScreen();
        printDuplicateResult(result);

        int groupIndex;
        if (result.groupCount == 1) {
            cout << "\nЕдинственная группа дубликатов выбрана автоматически." << endl;
            cout << "\nНажмите Enter для продолжения или 0 для выхода в меню...";
            char exitChoice[10];
            cin.getline(exitChoice, 10);
            if (strlen(exitChoice) == 1 && exitChoice[0] == '0') {
                continueProcessing = false;
                break;
            }
            groupIndex = 1;
        }
        else {
            cout << "\nВыберите группу дубликатов для обработки (1-" << result.groupCount << "): ";
            groupIndex = getValidInt("", true, 1);
        }

        if (groupIndex < 1 || groupIndex > result.groupCount) {
            cout << "Неверный номер группы!" << endl;
            cout << "\nНажмите Enter для продолжения...";
            cin.get();
            continue;
        }

        int idx = groupIndex - 1;
        string groupName = result.groups[idx].name;
        int groupSize = result.groups[idx].count;

        clearScreen();
        printDuplicateResult(result, idx);

        cout << "\nВыберите действие:" << endl;

        if (groupSize == 2) {
            cout << "1. Удалить один из дубликатов" << endl;
            cout << "0. Отмена" << endl;
        }
        else if (groupSize > 2) {
            cout << "1. Удалить все дубликаты (оставить один)" << endl;
            cout << "0. Отмена" << endl;
        }
        cout << "Ваш выбор: ";

        int action = getValidInt("", true, 0);

        if (action == 0) {
            continue;
        }

        if (groupSize == 2 && action == 1) {
            int selectedIndex = rand() % 2;

            vector<int> indicesToDelete;
            for (int i = 0; i < count; i++) {
                if (strcasecmp_custom(catalog[i].name, groupName.c_str()) == 0) {
                    indicesToDelete.push_back(i);
                }
            }

            if (indicesToDelete.size() >= 1 && selectedIndex < (int)indicesToDelete.size()) {
                int idxToDelete = indicesToDelete[selectedIndex];

                cout << "\nКомпьютер выбрал дубликат для удаления:" << endl;
                printGoodsTableWide(&catalog[idxToDelete]);

                if (deleteFoundItem(catalog, count, idxToDelete)) {
                    cout << "\nДубликат успешно удален!" << endl;
                }
                else {
                    cout << "\nОшибка при удалении!" << endl;
                }
            }
        }
        else if (groupSize > 2 && action == 1) {
            vector<int> indicesInGroup;
            for (int i = 0; i < count; i++) {
                if (strcasecmp_custom(catalog[i].name, groupName.c_str()) == 0) {
                    indicesInGroup.push_back(i);
                }
            }

            if (indicesInGroup.empty()) {
                cout << "\nОшибка: элементы не найдены!" << endl;
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                DuplicateResult newResult = findDuplicatesByName(catalog, count);
                freeDuplicateResult(result);
                result = newResult;
                if (result.groupCount == 0) break;
                continue;
            }

            int keepIndex;
            bool allIdentical = true;
            for (size_t i = 1; i < indicesInGroup.size(); i++) {
                if (!areGoodsIdentical(catalog[indicesInGroup[0]], catalog[indicesInGroup[i]])) {
                    allIdentical = false;
                    break;
                }
            }

            if (allIdentical) {
                keepIndex = rand() % indicesInGroup.size();
                cout << "\nКомпьютер выбрал оставляемый экземпляр:" << endl;
                printGoodsTableWide(&catalog[indicesInGroup[keepIndex]]);
            }
            else {
                cout << "\nВыберите номер дубликата, который хотите оставить (1-" << indicesInGroup.size() << "): ";
                int userChoice = getValidInt("", true, 1) - 1;
                if (userChoice < 0 || userChoice >= (int)indicesInGroup.size()) {
                    cout << "Неверный номер!" << endl;
                    cout << "\nНажмите Enter для продолжения...";
                    cin.get();
                    continue;
                }
                keepIndex = userChoice;
                cout << "\nОставлен следующий экземпляр:" << endl;
                printGoodsTableWide(&catalog[indicesInGroup[keepIndex]]);
            }

            int deletedCount = 0;
            for (int i = (int)indicesInGroup.size() - 1; i >= 0; i--) {
                if (i == keepIndex) continue;
                int idxToDelete = indicesInGroup[i];
                if (deleteFoundItem(catalog, count, idxToDelete)) {
                    deletedCount++;
                }
            }

            cout << "\nУдалено дубликатов: " << deletedCount << endl;
            cout << "Оставлен один экземпляр товара \"" << groupName << "\"." << endl;
        }

        DuplicateResult newResult = findDuplicatesByName(catalog, count);
        freeDuplicateResult(result);
        result = newResult;

        if (result.groupCount == 0) {
            cout << "\nДубликатов больше не осталось." << endl;
            cout << "\nНажмите Enter для продолжения...";
            cin.get();
            break;
        }

        cout << "\nОстались другие дубликаты. Продолжить?" << endl;
        cout << "1. Продолжить работу с дубликатами" << endl;
        cout << "0. Выйти в меню" << endl;
        cout << "Ваш выбор: ";

        int continueChoice = getValidInt("", true, 0);
        if (continueChoice == 0) {
            continueProcessing = false;
        }
    }
}

void freeSearchResult(SearchResult& result) {
    if (result.items != nullptr) {
        delete[] result.items;
        result.items = nullptr;
    }
    result.count = 0;
}

void printSearchResult(const SearchResult& result, const char* title) {
    cout << "\n=== " << title << " ===" << endl;

    if (result.count == 0 || result.items == nullptr) {
        cout << "Элементы не найдены." << endl;
        return;
    }

    cout << "Найдено элементов: " << result.count << endl;
    printTableHeaderWide();
    for (int i = 0; i < result.count; i++) {
        printGoodsTableWide(result.items[i]);
    }
    printTableSeparatorWide();
}

void editFoundItem(Goods* item, const char* fieldName) {
    if (item == nullptr) return;

    cout << "\n--- Редактирование " << fieldName << " ---" << endl;
    cout << "Текущее значение: " << endl;
    printGoodsTableWide(item);

    cout << "\nВыберите поле для редактирования:" << endl;
    cout << "1. Наименование" << endl;
    cout << "2. Количество" << endl;
    cout << "3. Цена" << endl;
    cout << "4. Дата поступления" << endl;
    cout << "0. Отмена" << endl;
    cout << "Ваш выбор: ";

    int choice = getValidInt("", true, 0);

    switch (choice) {
    case 1: {
        char newName[100];
        getValidString("Введите новое наименование: ", newName, 100);
        strcpy_s(item->name, sizeof(item->name), newName);
        cout << "Наименование успешно изменено!" << endl;
        break;
    }
    case 2: {
        int newQuantity = getValidInt("Введите новое количество: ", false, 1);
        item->quantity = newQuantity;
        cout << "Количество успешно изменено!" << endl;
        break;
    }
    case 3: {
        double newPrice = getValidDouble("Введите новую цену: ", false);
        item->price = newPrice;
        cout << "Цена успешно изменена!" << endl;
        break;
    }
    case 4: {
        cout << "Введите новую дату:" << endl;
        getValidDate(&item->day, &item->month, &item->year, "");
        cout << "Дата успешно изменена!" << endl;
        break;
    }
    case 0:
        cout << "Редактирование отменено." << endl;
        break;
    default:
        cout << "Неверный выбор!" << endl;
        break;
    }
}

bool deleteFoundItem(Goods*& arr, int& count, int index) {
    if (arr == nullptr || count <= 0 || index < 0 || index >= count) {
        return false;
    }

    Goods* newArr = new Goods[count - 1];

    for (int i = 0, j = 0; i < count; i++) {
        if (i != index) {
            newArr[j++] = arr[i];
        }
    }

    delete[] arr;
    arr = newArr;
    count--;

    return true;
}

void processSearchResult(Goods*& catalog, int& count, SearchResult& result, const char* title) {
    if (result.count == 0 || result.items == nullptr) {
        cout << "Нет элементов для обработки." << endl;
        return;
    }

    printSearchResult(result, title);

    cout << "\nВыберите действие:" << endl;
    cout << "1. Редактировать элемент" << endl;
    cout << "2. Удалить элемент" << endl;
    cout << "0. Вернуться в меню" << endl;
    cout << "Ваш выбор: ";

    int action = getValidInt("", true, 0);

    if (action == 0) return;

    cout << "Выберите номер элемента (1-" << result.count << "): ";
    int index = getValidInt("", true, 1);

    if (index < 1 || index > result.count) {
        cout << "Неверный номер элемента!" << endl;
        return;
    }

    Goods* selectedItem = result.items[index - 1];

    int itemIndex = -1;
    for (int i = 0; i < count; i++) {
        if (&catalog[i] == selectedItem) {
            itemIndex = i;
            break;
        }
    }

    if (itemIndex == -1) {
        cout << "Ошибка: элемент не найден в каталоге!" << endl;
        return;
    }

    if (action == 1) {
        editFoundItem(selectedItem, title);
        cout << "Внимание: редактирование может нарушить сортировку!" << endl;
    }
    else if (action == 2) {
        if (deleteFoundItem(catalog, count, itemIndex)) {
            cout << "Элемент успешно удален!" << endl;
        }
        else {
            cout << "Ошибка при удалении элемента!" << endl;
        }
    }
    else {
        cout << "Неверное действие!" << endl;
    }
}