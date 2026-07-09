#include "menu.h"
#include "io.h"
#include "file_operations.h"
#include "sorting.h"
#include "search.h"
#include <iostream>
#include <cstring>
#include <string>

using namespace std;

void printMainMenu() {
    cout << "\n========== ОДНОТАБЛИЧНАЯ БАЗА ДАННЫХ «ТОВАР» ==========" << endl;
    cout << "1. Добавить новую запись" << endl;
    cout << "2. Вывести все записи (подробно)" << endl;
    cout << "3. Вывести все записи (таблица)" << endl;
    cout << "4. Вывести товары (стоимость > 1 млн. руб. и срок > 1 мес.)" << endl;
    cout << "5. Отсортировать данные" << endl;
    cout << "6. Поиск данных" << endl;
    cout << "7. Найти и обработать дубликаты" << endl;
    cout << "8. Работа с файлами" << endl;
    cout << "0. Выход" << endl;
    cout << "========================================================" << endl;
    cout << "Ваш выбор: ";
}

void printSearchMenu() {
    cout << "\n--- ПОИСК ДАННЫХ ---" << endl;
    cout << "1. Поиск по количеству (линейный)" << endl;
    cout << "2. Поиск (начинается с...)" << endl;
    cout << "3. Поиск (содержит подстроку)" << endl;
    cout << "4. Поиск (диапазон первой буквы)" << endl;
    cout << "0. Вернуться в главное меню" << endl;
    cout << "Ваш выбор: ";
}

void printFileMenu() {
    cout << "\n--- РАБОТА С ФАЙЛАМИ ---" << endl;
    cout << "1. Создать новый файл базы данных" << endl;
    cout << "2. Сохранить данные в файл" << endl;
    cout << "3. Загрузить данные из файла" << endl;
    cout << "4. Дозаписать данные в файл" << endl;
    cout << "5. Удалить файл базы данных" << endl;
    cout << "6. Очистить динамическую память" << endl;
    cout << "7. Сменить режим работы с файлами" << endl;
    cout << "0. Вернуться в главное меню" << endl;
    cout << "Ваш выбор: ";
}

void printSortingMenu() {
    cout << "\n--- СОРТИРОВКА ДАННЫХ ---" << endl;
    cout << "Выберите поле для сортировки:" << endl;
    cout << "1. По наименованию" << endl;
    cout << "2. По количеству" << endl;
    cout << "3. По цене" << endl;
    cout << "4. По дате поступления" << endl;
    cout << "0. Назад" << endl;
    cout << "Ваш выбор: ";
}

void printOrderMenu() {
    cout << "Выберите порядок сортировки:" << endl;
    cout << "1. По возрастанию" << endl;
    cout << "2. По убыванию" << endl;
    cout << "Ваш выбор: ";
}

void menu(Goods*& catalog, int& capacity, int& count) {
    char inputBuffer[10];
    bool isRunning = true;
    bool inFileMenu = false;
    bool inSortMenu = false;
    bool inSearchMenu = false;
    int sortField = 0;
    bool sortAscending = true;

    while (isRunning) {
        if (!inFileMenu && !inSortMenu && !inSearchMenu) {
            clearScreen();
            printMainMenu();
        }
        else if (inFileMenu) {
            clearScreen();
            printFileMenu();
        }
        else if (inSortMenu) {
            clearScreen();
            printSortingMenu();
        }
        else if (inSearchMenu) {
            clearScreen();
            printSearchMenu();
        }

        cin.getline(inputBuffer, 10);

        if (strlen(inputBuffer) == 0) {
            cout << "Ошибка: ввод не может быть пустым! Нажмите Enter для продолжения...";
            cin.get();
            continue;
        }

        int choice = -1;

        if (strlen(inputBuffer) == 1 && inputBuffer[0] >= '0' && inputBuffer[0] <= '9') {
            choice = inputBuffer[0] - '0';
        }

        if (choice == -1) {
            cout << "Ошибка: введите корректный номер пункта меню!" << endl;
            cout << "Нажмите Enter для продолжения...";
            cin.get();
            continue;
        }

        if (inSortMenu) {
            if (choice == 0) {
                inSortMenu = false;
                continue;
            }
            if (choice >= 1 && choice <= 4) {
                if (count == 0) {
                    cout << "Ошибка: каталог пуст. Сначала добавьте товары." << endl;
                    cout << "Нажмите Enter для продолжения...";
                    cin.get();
                    inSortMenu = false;
                    continue;
                }

                sortField = choice;
                clearScreen();
                printOrderMenu();

                int orderChoice = getValidInt("", true, 1);
                while (orderChoice < 1 || orderChoice > 2) {
                    cout << "Ошибка: выберите 1 или 2: ";
                    orderChoice = getValidInt("", true, 1);
                }
                sortAscending = (orderChoice == 1);

                int (*compareFunc)(const Goods&, const Goods&, bool) = nullptr;
                const char* fieldName = "";

                switch (sortField) {
                case 1:
                    compareFunc = compareByName;
                    fieldName = "наименованию";
                    break;
                case 2:
                    compareFunc = compareByQuantity;
                    fieldName = "количеству";
                    break;
                case 3:
                    compareFunc = compareByPrice;
                    fieldName = "цене";
                    break;
                case 4:
                    compareFunc = compareByDate;
                    fieldName = "дате";
                    break;
                }

                quickSort(catalog, 0, count - 1, sortAscending, compareFunc);

                cout << "\nСортировка по " << fieldName << " ";
                cout << (sortAscending ? "(по возрастанию)" : "(по убыванию)") << " выполнена!" << endl;

                cout << "\n--- Отсортированный каталог ---" << endl;
                printTableHeaderWide();
                for (int i = 0; i < count; i++) {
                    printGoodsTableWide(&catalog[i]);
                }
                printTableSeparatorWide();

                inSortMenu = false;
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
            }
            else {
                cout << "Ошибка: неверный пункт меню!" << endl;
                cout << "Нажмите Enter для продолжения...";
                cin.get();
            }
            continue;
        }

        if (inSearchMenu) {
            if (choice == 0) {
                inSearchMenu = false;
                continue;
            }

            if (count == 0) {
                cout << "Ошибка: каталог пуст. Сначала добавьте товары." << endl;
                cout << "Нажмите Enter для продолжения...";
                cin.get();
                inSearchMenu = false;
                continue;
            }

            SearchResult result;
            result.items = nullptr;
            result.count = 0;
            const char* searchTitle = "";
            bool validSearch = true;
            bool hasMin = false, hasMax = false;
            char minChar = 'A', maxChar = 'Z';

            switch (choice) {
            case 1: {
                cout << "\n--- ПОИСК ПО КОЛИЧЕСТВУ ---" << endl;
                int searchQuantity = getValidInt("Введите количество для поиска: ", false, 1);
                result = linearSearchByQuantity(catalog, count, searchQuantity);
                searchTitle = "Результаты поиска по количеству";
                break;
            }
            case 2: {
                cout << "\n--- ПОИСК ТОВАРОВ, НАЗВАНИЕ КОТОРЫХ НАЧИНАЕТСЯ С... ---" << endl;
                char prefix[100];
                getValidString("Введите начало названия: ", prefix, 100);
                result = searchByNameStartsWith(catalog, count, prefix);
                searchTitle = "Результаты поиска (начинается с)";
                break;
            }
            case 3: {
                cout << "\n--- ПОИСК ТОВАРОВ, НАЗВАНИЕ КОТОРЫХ СОДЕРЖИТ... ---" << endl;
                char substring[100];
                getValidString("Введите подстроку для поиска: ", substring, 100);
                result = searchByNameContains(catalog, count, substring);
                searchTitle = "Результаты поиска (содержит)";
                break;
            }
            case 4: {
                cout << "\n--- ПОИСК ПО ДИАПАЗОНУ ПЕРВОЙ БУКВЫ ---" << endl;
                cout << "Введите границы диапазона (буквы A-Z)." << endl;
                cout << "Можно указать только одну границу, вторую оставить пустой." << endl;

                char minCharInput[10], maxCharInput[10];

                cout << "Нижняя граница (Enter для пропуска): ";
                cin.getline(minCharInput, 10);
                if (strlen(minCharInput) > 0) {
                    minChar = minCharInput[0];
                    hasMin = true;
                }

                cout << "Верхняя граница (Enter для пропуска): ";
                cin.getline(maxCharInput, 10);
                if (strlen(maxCharInput) > 0) {
                    maxChar = maxCharInput[0];
                    hasMax = true;
                }

                if (!hasMin && !hasMax) {
                    cout << "Ошибка: нужно указать хотя бы одну границу!" << endl;
                    validSearch = false;
                }
                else {
                    result = searchByNameRange(catalog, count, minChar, maxChar, hasMin, hasMax);
                    searchTitle = "Результаты поиска (диапазон)";
                }
                break;
            }
            default: {
                cout << "Ошибка: неверный пункт меню!" << endl;
                validSearch = false;
                break;
            }
            }

            if (validSearch && choice >= 1 && choice <= 4 && result.count > 0 && result.items != nullptr) {
                processSearchResult(catalog, count, result, searchTitle);
            }
            else if (validSearch && choice >= 1 && choice <= 4 && result.count == 0) {
                cout << "\n=== " << searchTitle << " ===" << endl;
                cout << "Элементы не найдены." << endl;
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
            }

            freeSearchResult(result);
            continue;
        }

        if (inFileMenu) {
            switch (choice) {
            case 0: {
                inFileMenu = false;
                break;
            }
            case 1: {
                clearScreen();
                char filename[256];
                cout << "\n--- Создание нового файла базы данных ---" << endl;
                cout << "Введите имя файла: ";
                cin.getline(filename, 256);

                ofstream* file = new_DB(filename);
                if (file != nullptr) {
                    file->close();
                    delete file;
                }
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                break;
            }
            case 2: {
                clearScreen();
                if (count == 0) {
                    cout << "Нет данных для сохранения. Сначала добавьте товары." << endl;
                }
                else {
                    char filename[256];
                    cout << "\n--- Сохранение данных в файл ---" << endl;
                    cout << "Введите имя файла: ";
                    cin.getline(filename, 256);

                    if (save_DB(filename, catalog, count)) {
                        cout << "Успешно сохранено " << count << " записей." << endl;
                    }
                }
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                break;
            }
            case 3: {
                clearScreen();
                char filename[256];
                cout << "\n--- Загрузка данных из файла ---" << endl;
                cout << "Введите имя файла: ";
                cin.getline(filename, 256);

                if (load_DB(filename, catalog, capacity, count)) {
                    cout << "Успешно загружено " << count << " записей." << endl;
                }
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                break;
            }
            case 4: {
                clearScreen();
                if (count == 0) {
                    cout << "Нет данных для дозаписи. Сначала добавьте товары." << endl;
                }
                else {
                    char filename[256];
                    cout << "\n--- Дозапись данных в файл ---" << endl;
                    cout << "Введите имя файла: ";
                    cin.getline(filename, 256);

                    if (append_DB(filename, catalog, count)) {
                        cout << "Успешно добавлено " << count << " записей." << endl;
                    }
                }
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                break;
            }
            case 5: {
                clearScreen();
                char filename[256];
                cout << "\n--- Удаление файла базы данных ---" << endl;
                cout << "Введите имя файла для удаления: ";
                cin.getline(filename, 256);

                remove_DB(filename);
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                break;
            }
            case 6: {
                clearScreen();
                cout << "\n--- Очистка динамической памяти ---" << endl;
                clear(catalog, capacity, count);
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
                break;
            }
            case 7: {
                chooseFileMode();
                break;
            }
            default: {
                cout << "Ошибка: неверный пункт меню!" << endl;
                cout << "Нажмите Enter для продолжения...";
                cin.get();
                break;
            }
            }
            continue;
        }

        switch (choice) {
        case 1: {
            clearScreen();
            Goods* temp = new Goods[capacity + 1];
            for (int i = 0; i < capacity; i++) {
                temp[i] = catalog[i];
            }

            if (inputGoodsWithExit(&temp[capacity])) {
                delete[] catalog;
                catalog = temp;
                capacity++;
                count++;
            }
            else {
                delete[] temp;
            }

            cout << "\nНажмите Enter для продолжения...";
            cin.get();
            break;
        }
        case 2: {
            clearScreen();
            if (count == 0) {
                cout << "Каталог пуст. Сначала добавьте товары." << endl;
            }
            else {
                cout << "\n--- Подробный вывод каталога ---" << endl;
                for (int i = 0; i < count; i++) {
                    printGoodsVerbose(&catalog[i]);
                }
            }
            cout << "\nНажмите Enter для продолжения...";
            cin.get();
            break;
        }
        case 3: {
            clearScreen();
            if (count == 0) {
                cout << "Каталог пуст. Сначала добавьте товары." << endl;
            }
            else {
                cout << "\n--- Вывод каталога в табличном формате ---" << endl;
                printTableHeaderWide();
                for (int i = 0; i < count; i++) {
                    printGoodsTableWide(&catalog[i]);
                }
                printTableSeparatorWide();
            }
            cout << "\nНажмите Enter для продолжения...";
            cin.get();
            break;
        }
        case 4: {
            processFourthPoint(catalog, count);
            break;
        }
        case 5: {
            if (count == 0) {
                clearScreen();
                cout << "Каталог пуст. Сначала добавьте товары." << endl;
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
            }
            else {
                inSortMenu = true;
            }
            break;
        }
        case 6: {
            if (count == 0) {
                clearScreen();
                cout << "Каталог пуст. Сначала добавьте товары." << endl;
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
            }
            else {
                inSearchMenu = true;
            }
            break;
        }
        case 7: {
            if (count == 0) {
                clearScreen();
                cout << "Каталог пуст. Сначала добавьте товары." << endl;
                cout << "\nНажмите Enter для продолжения...";
                cin.get();
            }
            else {
                DuplicateResult dupResult = findDuplicatesByName(catalog, count);
                if (dupResult.groupCount > 0) {
                    processDuplicateResult(catalog, count, dupResult);
                }
                else {
                    cout << "\n=== ДУБЛИКАТЫ ===\nДубликаты не найдены." << endl;
                    cout << "\nНажмите Enter для продолжения...";
                    cin.get();
                }
                freeDuplicateResult(dupResult);
            }
            break;
        }
        case 8: {
            inFileMenu = true;
            break;
        }
        case 0: {
            isRunning = false;
            break;
        }
        default: {
            cout << "Ошибка: неверный пункт меню!" << endl;
            cout << "Нажмите Enter для продолжения...";
            cin.get();
            break;
        }
        }
    }
}