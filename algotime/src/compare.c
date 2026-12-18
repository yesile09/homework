#include "compare.h"

int CompareAscending(const void* first, const void* second)
{
    // qsort передаёт адреса элементов как const void*. Мы знаем, что
    // в массиве лежат int, поэтому приводим указатели к const int*
    // и разыменовываем, чтобы получить сами числа.
    int firstValue = *(const int*)first;
    int secondValue = *(const int*)second;
    // Вместо вычитания (оно может переполниться) сравниваем напрямую.
    // Выражение (a > b) - (a < b) даёт 1, 0 или -1.
    return (firstValue > secondValue) - (firstValue < secondValue);
}
