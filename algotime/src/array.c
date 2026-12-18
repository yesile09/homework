#include "array.h"

#include <stdlib.h>

int RandomInRange(int maxValue)
{
    // rand() даёт числа до RAND_MAX (на некоторых системах всего 32767).
    // Склеиваем два вызова, чтобы покрыть диапазон побольше.
    long long wide = (long long)rand() * (RAND_MAX + 1LL) + rand();
    // Остаток от деления на (maxValue + 1) даёт число из [0, maxValue].
    return (int)(wide % (maxValue + 1LL));
}

int* CreateRandomArray(int count, int maxValue)
{
    // Выделяем память под count целых чисел.
    int* data = (int*)malloc(count * sizeof(*data));
    // malloc вернул NULL -- памяти не хватило, сообщаем об этом вызывающему.
    if (data == NULL)
    {
        return NULL;
    }
    // Заполняем каждую ячейку случайным числом.
    for (int i = 0; i < count; ++i)
    {
        data[i] = RandomInRange(maxValue);
    }
    return data;
}
