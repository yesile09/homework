#include "output.h"

#include <stdio.h>

int WriteResults(const char* filename, const Params* params,
                 const Results* results)
{
    // "w": создать файл или очистить, если он уже есть.
    FILE* file = fopen(filename, "w");
    if (file == NULL)
    {
        return 0;
    }
    fprintf(file, "N = %d, K = %d, M = %d\n", params->count,
            params->repeats, params->maxValue);
    fprintf(file, "a) linear search x K (unsorted): %f s, found %d\n",
            results->linearSeconds, results->linearFound);
    fprintf(file, "b) quick sort: %f s\n", results->sortSeconds);
    fprintf(file, "c) binary search x K (sorted):   %f s, found %d\n",
            results->binarySeconds, results->binaryFound);
    // Закрываем файл: только тогда буфер реально записывается на диск.
    fclose(file);
    return 1;
}
