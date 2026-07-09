#pragma once

#include "data_structure.h"

int compareByName(const Goods& a, const Goods& b, bool ascending);
int compareByQuantity(const Goods& a, const Goods& b, bool ascending);
int compareByPrice(const Goods& a, const Goods& b, bool ascending);
int compareByDate(const Goods& a, const Goods& b, bool ascending);

void quickSort(Goods* arr, int left, int right, bool ascending,
    int (*compare)(const Goods&, const Goods&, bool));