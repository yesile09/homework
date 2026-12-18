#ifndef SORTBENCH_INCLUDE_ARGS_H_
#define SORTBENCH_INCLUDE_ARGS_H_

#include "experiment.h"

// Разбирает аргументы командной строки: N K M.
// Возвращает 1 при успехе, 0 если аргументы неверные.
int ParseArgs(int argc, char** argv, Params* params);

#endif  // SORTBENCH_INCLUDE_ARGS_H_
