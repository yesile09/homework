#ifndef SORTBENCH_INCLUDE_OUTPUT_H_
#define SORTBENCH_INCLUDE_OUTPUT_H_

#include "experiment.h"

// Записывает параметры и результаты замеров в текстовый файл filename.
// Возвращает 1 при успехе, 0 если файл открыть не удалось.
int WriteResults(const char* filename, const Params* params,
                 const Results* results);

#endif  // SORTBENCH_INCLUDE_OUTPUT_H_
