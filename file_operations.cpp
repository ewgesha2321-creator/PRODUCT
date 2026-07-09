#include "file_operations.h"
#include "io.h"
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

bool useBinaryMode = false;

ofstream* new_DB(const char* filename) {
    if (fileExists(filename)) {
        cerr << "Ошибка: файл \"" << filename << "\" уже существует!" << endl;
        cerr << "Невозможно создать файл с таким же именем." << endl;
        return nullptr;
    }

    ios::openmode mode = ios::out;
    if (useBinaryMode) {
        mode |= ios::binary;
    }

    ofstream* file = new ofstream(filename, mode);

    if (file->fail()) {
        cerr << "Ошибка: не удалось создать файл \"" << filename << "\"!" << endl;
        delete file;
        return nullptr;
    }

    cout << "Файл \"" << filename << "\" успешно создан!" << endl;
    return file;
}

bool remove_DB(const char* filename) {
    if (!fileExists(filename)) {
        cerr << "Ошибка: файл \"" << filename << "\" не существует!" << endl;
        return false;
    }

    if (remove(filename) == 0) {
        cout << "Файл \"" << filename << "\" успешно удален!" << endl;
        return true;
    }
    else {
        cerr << "Ошибка: не удалось удалить файл \"" << filename << "\"!" << endl;
        return false;
    }
}

void clear(Goods*& catalog, int& capacity, int& count) {
    if (catalog != nullptr) {
        delete[] catalog;
        catalog = nullptr;
    }
    capacity = 0;
    count = 0;
    cout << "Динамическая память очищена!" << endl;
}

bool save_DB_text(const char* filename, Goods* catalog, int count) {
    ofstream file(filename, ios::out);

    if (file.fail()) {
        cerr << "Ошибка: не удалось открыть файл \"" << filename << "\" для записи!" << endl;
        return false;
    }

    file << count << endl;

    for (int i = 0; i < count; i++) {
        file << catalog[i].name << endl;
        file << catalog[i].quantity << endl;
        file << fixed << setprecision(2) << catalog[i].price << endl;
        file << catalog[i].day << " " << catalog[i].month << " " << catalog[i].year << endl;
    }

    file.close();
    return true;
}

bool save_DB_binary(const char* filename, Goods* catalog, int count) {
    ofstream file(filename, ios::out | ios::binary);

    if (file.fail()) {
        cerr << "Ошибка: не удалось открыть файл \"" << filename << "\" для записи!" << endl;
        return false;
    }

    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (int i = 0; i < count; i++) {
        file.write(catalog[i].name, sizeof(catalog[i].name));
        file.write(reinterpret_cast<const char*>(&catalog[i].quantity), sizeof(catalog[i].quantity));
        file.write(reinterpret_cast<const char*>(&catalog[i].price), sizeof(catalog[i].price));
        file.write(reinterpret_cast<const char*>(&catalog[i].day), sizeof(catalog[i].day));
        file.write(reinterpret_cast<const char*>(&catalog[i].month), sizeof(catalog[i].month));
        file.write(reinterpret_cast<const char*>(&catalog[i].year), sizeof(catalog[i].year));
    }

    file.close();
    return true;
}

bool save_DB(const char* filename, Goods* catalog, int count) {
    if (useBinaryMode) {
        return save_DB_binary(filename, catalog, count);
    }
    else {
        return save_DB_text(filename, catalog, count);
    }
}

bool load_DB_text(const char* filename, Goods*& catalog, int& capacity, int& count) {
    if (!fileExists(filename)) {
        cerr << "Ошибка: файл \"" << filename << "\" не существует!" << endl;
        return false;
    }

    ifstream file(filename, ios::in);

    if (file.fail()) {
        cerr << "Ошибка: не удалось открыть файл \"" << filename << "\" для чтения!" << endl;
        return false;
    }

    int newCount;
    file >> newCount;

    if (file.fail()) {
        cerr << "Ошибка: файл поврежден или имеет неверный формат!" << endl;
        file.close();
        return false;
    }

    clear(catalog, capacity, count);

    catalog = new Goods[newCount];
    capacity = newCount;
    count = 0;

    for (int i = 0; i < newCount; i++) {
        file.ignore();
        file.getline(catalog[i].name, 100);
        file >> catalog[i].quantity;
        file >> catalog[i].price;
        file >> catalog[i].day >> catalog[i].month >> catalog[i].year;

        if (file.fail()) {
            cerr << "Ошибка: файл поврежден! Загружено только " << i << " записей." << endl;
            file.close();
            return false;
        }

        count++;
    }

    file.close();
    return true;
}

bool load_DB_binary(const char* filename, Goods*& catalog, int& capacity, int& count) {
    if (!fileExists(filename)) {
        cerr << "Ошибка: файл \"" << filename << "\" не существует!" << endl;
        return false;
    }

    ifstream file(filename, ios::in | ios::binary);

    if (file.fail()) {
        cerr << "Ошибка: не удалось открыть файл \"" << filename << "\" для чтения!" << endl;
        return false;
    }

    int newCount;
    file.read(reinterpret_cast<char*>(&newCount), sizeof(newCount));

    if (file.fail()) {
        cerr << "Ошибка: файл поврежден или имеет неверный формат!" << endl;
        file.close();
        return false;
    }

    clear(catalog, capacity, count);

    catalog = new Goods[newCount];
    capacity = newCount;
    count = 0;

    for (int i = 0; i < newCount; i++) {
        file.read(catalog[i].name, sizeof(catalog[i].name));
        file.read(reinterpret_cast<char*>(&catalog[i].quantity), sizeof(catalog[i].quantity));
        file.read(reinterpret_cast<char*>(&catalog[i].price), sizeof(catalog[i].price));
        file.read(reinterpret_cast<char*>(&catalog[i].day), sizeof(catalog[i].day));
        file.read(reinterpret_cast<char*>(&catalog[i].month), sizeof(catalog[i].month));
        file.read(reinterpret_cast<char*>(&catalog[i].year), sizeof(catalog[i].year));

        if (file.fail()) {
            cerr << "Ошибка: файл поврежден! Загружено только " << i << " записей." << endl;
            file.close();
            return false;
        }

        count++;
    }

    file.close();
    return true;
}

bool load_DB(const char* filename, Goods*& catalog, int& capacity, int& count) {
    if (useBinaryMode) {
        return load_DB_binary(filename, catalog, capacity, count);
    }
    else {
        return load_DB_text(filename, catalog, capacity, count);
    }
}

bool append_DB_text(const char* filename, Goods* catalog, int count) {
    if (!fileExists(filename)) {
        cerr << "Ошибка: файл \"" << filename << "\" не существует!" << endl;
        return false;
    }

    ifstream readFile(filename, ios::in);
    int existingCount = 0;
    Goods* tempCatalog = nullptr;

    if (readFile.is_open()) {
        readFile >> existingCount;
        if (existingCount > 0) {
            tempCatalog = new Goods[existingCount];
            for (int i = 0; i < existingCount; i++) {
                readFile.ignore();
                readFile.getline(tempCatalog[i].name, 100);
                readFile >> tempCatalog[i].quantity;
                readFile >> tempCatalog[i].price;
                readFile >> tempCatalog[i].day >> tempCatalog[i].month >> tempCatalog[i].year;
            }
        }
        readFile.close();
    }

    int newTotalCount = existingCount + count;
    Goods* newCatalog = new Goods[newTotalCount];

    for (int i = 0; i < existingCount; i++) {
        newCatalog[i] = tempCatalog[i];
    }

    for (int i = 0; i < count; i++) {
        newCatalog[existingCount + i] = catalog[i];
    }

    ofstream file(filename, ios::out);
    bool success = false;

    if (!file.fail()) {
        file << newTotalCount << endl;
        for (int i = 0; i < newTotalCount; i++) {
            file << newCatalog[i].name << endl;
            file << newCatalog[i].quantity << endl;
            file << fixed << setprecision(2) << newCatalog[i].price << endl;
            file << newCatalog[i].day << " " << newCatalog[i].month << " " << newCatalog[i].year << endl;
        }
        file.close();
        success = true;
    }

    if (tempCatalog != nullptr) {
        delete[] tempCatalog;
    }
    delete[] newCatalog;

    if (success) {
        cout << "Данные успешно добавлены в файл \"" << filename << "\"!" << endl;
        cout << "Добавлено записей: " << count << endl;
        cout << "Всего записей в файле: " << newTotalCount << endl;
    }
    else {
        cerr << "Ошибка: не удалось выполнить дозапись в файл \"" << filename << "\"!" << endl;
    }

    return success;
}

bool append_DB_binary(const char* filename, Goods* catalog, int count) {
    if (!fileExists(filename)) {
        cerr << "Ошибка: файл \"" << filename << "\" не существует!" << endl;
        return false;
    }

    ifstream readFile(filename, ios::in | ios::binary);
    int existingCount = 0;
    Goods* tempCatalog = nullptr;

    if (readFile.is_open()) {
        readFile.read(reinterpret_cast<char*>(&existingCount), sizeof(existingCount));
        if (existingCount > 0) {
            tempCatalog = new Goods[existingCount];
            for (int i = 0; i < existingCount; i++) {
                readFile.read(tempCatalog[i].name, sizeof(tempCatalog[i].name));
                readFile.read(reinterpret_cast<char*>(&tempCatalog[i].quantity), sizeof(tempCatalog[i].quantity));
                readFile.read(reinterpret_cast<char*>(&tempCatalog[i].price), sizeof(tempCatalog[i].price));
                readFile.read(reinterpret_cast<char*>(&tempCatalog[i].day), sizeof(tempCatalog[i].day));
                readFile.read(reinterpret_cast<char*>(&tempCatalog[i].month), sizeof(tempCatalog[i].month));
                readFile.read(reinterpret_cast<char*>(&tempCatalog[i].year), sizeof(tempCatalog[i].year));
            }
        }
        readFile.close();
    }

    int newTotalCount = existingCount + count;
    Goods* newCatalog = new Goods[newTotalCount];

    for (int i = 0; i < existingCount; i++) {
        newCatalog[i] = tempCatalog[i];
    }

    for (int i = 0; i < count; i++) {
        newCatalog[existingCount + i] = catalog[i];
    }

    ofstream file(filename, ios::out | ios::binary);
    bool success = false;

    if (!file.fail()) {
        file.write(reinterpret_cast<const char*>(&newTotalCount), sizeof(newTotalCount));
        for (int i = 0; i < newTotalCount; i++) {
            file.write(newCatalog[i].name, sizeof(newCatalog[i].name));
            file.write(reinterpret_cast<const char*>(&newCatalog[i].quantity), sizeof(newCatalog[i].quantity));
            file.write(reinterpret_cast<const char*>(&newCatalog[i].price), sizeof(newCatalog[i].price));
            file.write(reinterpret_cast<const char*>(&newCatalog[i].day), sizeof(newCatalog[i].day));
            file.write(reinterpret_cast<const char*>(&newCatalog[i].month), sizeof(newCatalog[i].month));
            file.write(reinterpret_cast<const char*>(&newCatalog[i].year), sizeof(newCatalog[i].year));
        }
        file.close();
        success = true;
    }

    if (tempCatalog != nullptr) {
        delete[] tempCatalog;
    }
    delete[] newCatalog;

    if (success) {
        cout << "Данные успешно добавлены в файл \"" << filename << "\"!" << endl;
        cout << "Добавлено записей: " << count << endl;
        cout << "Всего записей в файле: " << newTotalCount << endl;
    }
    else {
        cerr << "Ошибка: не удалось выполнить дозапись в файл \"" << filename << "\"!" << endl;
    }

    return success;
}

bool append_DB(const char* filename, Goods* catalog, int count) {
    if (useBinaryMode) {
        return append_DB_binary(filename, catalog, count);
    }
    else {
        return append_DB_text(filename, catalog, count);
    }
}

void chooseFileMode() {
    clearScreen();
    cout << "\n--- Выбор режима работы с файлами ---" << endl;
    cout << "1. Текстовый режим" << endl;
    cout << "2. Бинарный режим" << endl;
    cout << "Ваш выбор: ";

    int choice = getValidInt("", true, 1);

    if (choice == 1) {
        useBinaryMode = false;
        cout << "Выбран ТЕКСТОВЫЙ режим работы с файлами." << endl;
    }
    else {
        useBinaryMode = true;
        cout << "Выбран БИНАРНЫЙ режим работы с файлами." << endl;
    }

    cout << "\nНажмите Enter для продолжения...";
    cin.get();
}