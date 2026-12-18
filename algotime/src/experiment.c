#include "experiment.h"

#include <stdlib.h>

#include "array.h"
#include "compare.h"
#include "search.h"
#include "timer.h"

// Ищет каждый из repeats ключей функцией search.
// Возвращает, сколько ключей нашлось.
static int SearchAll(const int* data, int count, const int* keys,
                     int repeats, SearchFunction search)
{
    int found = 0;
    for (int i = 0; i < repeats; ++i)
    {
        // Индекс >= 0 означает, что ключ найден.
        if (search(data, count, keys[i], CompareAscending) >= 0)
        {
            ++found;
        }
    }
    return found;
}

int RunExperiment(const Params* params, Results* results)
{
    // Массив для поиска и набор из K случайных ключей. Ключи создаём
    // заранее, чтобы их генерация не попала в замер времени.
    int* data = CreateRandomArray(params->count, params->maxValue);
    int* keys = CreateRandomArray(params->repeats, params->maxValue);
    if (data == NULL || keys == NULL)
    {
        // free(NULL) безопасен, поэтому освобождаем оба указателя.
        free(data);
        free(keys);
        return 0;
    }

    // а) K линейных поисков в неотсортированном массиве.
    clock_t start = StartTimer();
    results->linearFound = SearchAll(data, params->count, keys,
                                     params->repeats, LinearSearch);
    results->linearSeconds = StopTimer(start);

    // б) быстрая сортировка стандартной функцией qsort. Аргументы:
    // массив, число элементов, размер одного элемента в байтах и наш
    // компаратор, по которому qsort решает, какой элемент больше.
    start = StartTimer();
    qsort(data, params->count, sizeof(*data), CompareAscending);
    results->sortSeconds = StopTimer(start);

    // в) K бинарных поисков (те же ключи) в отсортированном массиве.
    start = StartTimer();
    results->binaryFound = SearchAll(data, params->count, keys,
                                     params->repeats, BinarySearch);
    results->binarySeconds = StopTimer(start);

    free(data);
    free(keys);
    return 1;
}
