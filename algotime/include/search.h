#ifndef SORTBENCH_INCLUDE_SEARCH_H_
#define SORTBENCH_INCLUDE_SEARCH_H_

#include "compare.h"

// Тип функции поиска (чтобы передавать LinearSearch и BinarySearch
// в одну и ту же функцию замера).
typedef int (*SearchFunction)(const int* data, int count, int key,
                              Comparator cmp);

// Линейный поиск key в любом массиве. Возвращает индекс найденного
// элемента или -1, если такого элемента нет.
int LinearSearch(const int* data, int count, int key, Comparator cmp);

// Бинарный поиск key в массиве, отсортированном в порядке cmp.
// Возвращает индекс найденного элемента или -1, если его нет.
int BinarySearch(const int* data, int count, int key, Comparator cmp);

#endif  // SORTBENCH_INCLUDE_SEARCH_H_
