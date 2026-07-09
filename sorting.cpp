#include "sorting.h"
#include <cstring>

using namespace std;

int compareByName(const Goods& a, const Goods& b, bool ascending) {
    int cmp = strcmp(a.name, b.name);
    if (ascending) return cmp;
    return -cmp;
}

int compareByQuantity(const Goods& a, const Goods& b, bool ascending) {
    if (ascending) {
        return a.quantity - b.quantity;
    }
    else {
        return b.quantity - a.quantity;
    }
}

int compareByPrice(const Goods& a, const Goods& b, bool ascending) {
    if (ascending) {
        if (a.price < b.price) return -1;
        if (a.price > b.price) return 1;
        return 0;
    }
    else {
        if (a.price < b.price) return 1;
        if (a.price > b.price) return -1;
        return 0;
    }
}

int compareByDate(const Goods& a, const Goods& b, bool ascending) {
    int dateA = a.year * 365 + a.month * 30 + a.day;
    int dateB = b.year * 365 + b.month * 30 + b.day;
    if (ascending) {
        return dateA - dateB;
    }
    else {
        return dateB - dateA;
    }
}

void quickSort(Goods* arr, int left, int right, bool ascending,
    int (*compare)(const Goods&, const Goods&, bool)) {
    if (left >= right) return;

    int i = left, j = right;
    Goods pivot = arr[(left + right) / 2];

    while (i <= j) {
        while (compare(arr[i], pivot, ascending) < 0) i++;
        while (compare(arr[j], pivot, ascending) > 0) j--;

        if (i <= j) {
            Goods temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    quickSort(arr, left, j, ascending, compare);
    quickSort(arr, i, right, ascending, compare);
}