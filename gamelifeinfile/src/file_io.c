#include "file_io.h"
#include <stdio.h>

enum { MAX_FILENAME_LEN = 64 };

/* Считывает матрицу клеток из открытого файлового потока */
static int readCellsData(FILE *file, Grid *grid) {
    int size = grid->size;

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            int val = 0;
            if (fscanf(file, "%d", &val) != 1 || (val != 0 && val != 1)) {
                return 0;
            }
            grid->cells[row][col] = val;
        }
    }
    return 1;
}

Grid *loadGridFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }

    int size = 0;
    if (fscanf(file, "%d", &size) != 1 || size <= 0) {
        fclose(file);
        return NULL;
    }

    Grid *grid = createGrid(size);
    if (!grid) {
        fclose(file);
        return NULL;
    }

    if (!readCellsData(file, grid)) {
        destroyGrid(grid);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return grid;
}

int saveGridToFile(const Grid *grid, int iteration) {
    char filename[MAX_FILENAME_LEN];
    snprintf(filename, sizeof(filename), "output_%d.txt", iteration);

    FILE *file = fopen(filename, "w");
    if (!file) {
        return 0;
    }

    int size = grid->size;
    fprintf(file, "%d\n", size);

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            fprintf(file, "%d%c", grid->cells[row][col],
                    (col == size - 1) ? '\n' : ' ');
        }
    }

    fclose(file);
    return 1;
}

