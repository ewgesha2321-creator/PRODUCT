#ifndef SEARCH_H
#define SEARCH_H

#include "data_structure.h"
#include <vector>

struct SearchResult {
    Goods** items;
    int count;
};

struct DuplicateGroup {
    Goods** items;
    int count;
    char name[100];
};

struct DuplicateResult {
    DuplicateGroup* groups;
    int groupCount;
};

SearchResult linearSearchByQuantity(Goods* arr, int n, int searchQuantity);
SearchResult searchByNameStartsWith(Goods* arr, int n, const char* prefix);
SearchResult searchByNameContains(Goods* arr, int n, const char* substring);
SearchResult searchByNameRange(Goods* arr, int n, char minChar, char maxChar, bool hasMin, bool hasMax);
DuplicateResult findDuplicatesByName(Goods* arr, int n);
void freeDuplicateResult(DuplicateResult& result);
void printDuplicateResult(const DuplicateResult& result, int highlightGroupIndex = -1);
void processDuplicateResult(Goods*& catalog, int& count, DuplicateResult& result);

void freeSearchResult(SearchResult& result);
void printSearchResult(const SearchResult& result, const char* title);
void editFoundItem(Goods* item, const char* fieldName);
bool deleteFoundItem(Goods*& arr, int& count, int index);
void processSearchResult(Goods*& catalog, int& count, SearchResult& result, const char* title);
void printTableHeaderWide();
void printTableSeparatorWide();
void printGoodsTableWide(const Goods* item);

#endif