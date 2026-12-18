#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "args.h"
#include "experiment.h"
#include "output.h"

// Файл, куда программа записывает результаты.
#define OUTPUT_FILE "output.txt"

int main(int argc, char** argv)
{
    Params params;
    Results results;

    if (!ParseArgs(argc, argv, &params))
    {
        fprintf(stderr, "Usage: %s N K M\n", argv[0]);
        return 1;
    }
    // Инициализируем генератор случайных чисел текущим временем.
    srand((unsigned int)time(NULL));
    if (!RunExperiment(&params, &results))
    {
        fprintf(stderr, "Error: not enough memory\n");
        return 1;
    }
    if (!WriteResults(OUTPUT_FILE, &params, &results))
    {
        fprintf(stderr, "Error: cannot write %s\n", OUTPUT_FILE);
        return 1;
    }
    return 0;
}
