#include "file_io.h"
#include "grid.h"
#include "simulation.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Структура для хранения параметров запуска из командной строки */
typedef struct {
    const char *inputPath;
    int stepCount;
    int dumpEachStep;
} Config;

/* Безопасно преобразует строку в неотрицательное целое число */
static int parseNonNegativeInt(const char *str, int *result) {
    char *endPtr = NULL;
    errno = 0;
    long val = strtol(str, &endPtr, 10);

    if (errno != 0 || endPtr == str || *endPtr != '\0') {
        return 0;
    }
    if (val < 0 || val > INT_MAX) {
        return 0;
    }

    *result = (int)val;
    return 1;
}

/* Разбирает и проверяет аргументы командной строки */
static int parseArguments(int argc, char **argv, Config *config) {
    if (argc < 3 || argc > 4) {
        return 0;
    }

    config->inputPath = *(argv + 1);
    config->dumpEachStep = 0;

    if (!parseNonNegativeInt(*(argv + 2), &config->stepCount)) {
        return 0;
    }

    if (argc == 4) {
        if (strcmp(*(argv + 3), "-d") == 0) {
            config->dumpEachStep = 1;
        } else {
            return 0;
        }
    }

    return 1;
}

int main(int argc, char **argv) {
    Config config;
    if (!parseArguments(argc, argv, &config)) {
        fprintf(stderr, "Usage: %s <input.txt> <steps k> [-d]\n", *argv);
        return EXIT_FAILURE;
    }

    Grid *grid = loadGridFromFile(config.inputPath);
    if (!grid) {
        fprintf(stderr, "Error: failed to read %s.\n", config.inputPath);
        return EXIT_FAILURE;
    }

    if (!runSimulation(grid, config.stepCount, config.dumpEachStep)) {
        fprintf(stderr, "Error: simulation or file write failed.\n");
        destroyGrid(grid);
        return EXIT_FAILURE;
    }

    destroyGrid(grid);
    return EXIT_SUCCESS;
}


