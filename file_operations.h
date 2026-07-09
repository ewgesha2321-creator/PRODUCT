#pragma once

#include <fstream>
#include <string>
#include "data_structure.h"

using namespace std;

extern bool useBinaryMode;

ofstream* new_DB(const char* filename);
bool remove_DB(const char* filename);
void clear(Goods*& catalog, int& capacity, int& count);
bool save_DB_text(const char* filename, Goods* catalog, int count);
bool save_DB_binary(const char* filename, Goods* catalog, int count);
bool save_DB(const char* filename, Goods* catalog, int count);
bool load_DB_text(const char* filename, Goods*& catalog, int& capacity, int& count);
bool load_DB_binary(const char* filename, Goods*& catalog, int& capacity, int& count);
bool load_DB(const char* filename, Goods*& catalog, int& capacity, int& count);
bool append_DB_text(const char* filename, Goods* catalog, int count);
bool append_DB_binary(const char* filename, Goods* catalog, int count);
bool append_DB(const char* filename, Goods* catalog, int count);
void chooseFileMode();