#include "grid.h"
#include <stdlib.h>

Grid *createGrid(int size) {
    Grid *grid = (Grid *)malloc(sizeof(Grid));
    if (!grid) {
        return NULL;
    }

    grid->size = size;
    grid->cells = (int **)malloc(size * sizeof(int *));
    if (!grid->cells) {
        free(grid);
        return NULL;
    }

    for (int row = 0; row < size; ++row) {
        grid->cells[row] = (int *)calloc(size, sizeof(int));
        if (!grid->cells[row]) {
            for (int prev = 0; prev < row; ++prev) {
                free(grid->cells[prev]);
            }
            free(grid->cells);
            free(grid);
            return NULL;
        }
    }

    return grid;
}

void destroyGrid(Grid *grid) {
    if (!grid) {
        return;
    }

    for (int row = 0; row < grid->size; ++row) {
        free(grid->cells[row]);
    }
    free(grid->cells);
    free(grid);
}

