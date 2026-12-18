#include "args.h"

#include <limits.h>
#include <stdlib.h>

// Переводит строку text в число. Возвращает 1, если вся строка --
// корректное число из [minValue, INT_MAX - 1]; иначе 0.
static int ParseInt(const char* text, int minValue, int* value)
{
    char* end = NULL;
    long number = strtol(text, &end, 10);
    // *end != '\0' значит, что в строке остались посторонние символы.
    if (end == text || *end != '\0')
    {
        return 0;
    }
    if (number < minValue || number >= INT_MAX)
    {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int ParseArgs(int argc, char** argv, Params* params)
{
    // argv[0] -- имя программы, затем ровно три параметра.
    if (argc != 4)
    {
        return 0;
    }
    // N и K должны быть положительными, M -- неотрицательным.
    return ParseInt(argv[1], 1, &params->count) &&
           ParseInt(argv[2], 1, &params->repeats) &&
           ParseInt(argv[3], 0, &params->maxValue);
}
