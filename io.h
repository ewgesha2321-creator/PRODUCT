#pragma once

#include "data_structure.h"

void clearInput();
void clearScreen();
bool fileExists(const char* filename);
bool confirmAction(const char* actionName);
int getValidInt(const char* prompt, bool allowZero = true, int minValue = 0);
int getValidIntWithExit(const char* prompt, bool allowZero = true, int minValue = 0);
double getValidDouble(const char* prompt, bool allowZero = true);
void getValidString(const char* prompt, char* dest, int maxLen);
bool getFilenameWithExit(char* dest, int maxLen, const char* prompt);
bool isValidDate(int day, int month, int year);
void getValidDate(int* day, int* month, int* year, const char* prompt);
bool getValidDateWithExit(int* day, int* month, int* year, const char* prompt);
void inputGoods(Goods* item);
bool inputGoodsWithExit(Goods* item);
void printGoodsVerbose(const Goods* item);
void printGoodsTable(const Goods* item);
void printTableHeader();
void printTableSeparator();
int daysSinceArrival(const Goods* item, int currentDay, int currentMonth, int currentYear);
void processFourthPoint(Goods* catalog, int count);
void copyGoodsArray(Goods* dest, const Goods* src, int n);