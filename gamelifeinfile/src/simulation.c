#include "simulation.h"
#include "file_io.h"

/* Подсчитывает число живых соседей вокруг клетки (row, col) */
static int countAliveNeighbors(const Grid *grid, int row, int col) {
    int aliveNeighbors = 0;
    int size = grid->size;

    for (int dRow = -1; dRow <= 1; ++dRow) {
        for (int dCol = -1; dCol <= 1; ++dCol) {
            if (dRow == 0 && dCol == 0) {
                continue;
            }
            int nextRow = row + dRow;
            int nextCol = col + dCol;
            if (nextRow >= 0 && nextRow < size &&
                nextCol >= 0 && nextCol < size) {
                aliveNeighbors += grid->cells[nextRow][nextCol];
            }
        }
    }

    return aliveNeighbors;
}

/* Определяет состояние клетки в следующем поколении по правилам */
static int computeNextCellState(int currentState, int aliveNeighbors) {
    if (currentState == 0) {
        return (aliveNeighbors == 3) ? 1 : 0;
    }
    return (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
}

/* Рассчитывает следующее поколение из currentGrid в nextGrid */
static void computeNextGeneration(const Grid *currentGrid, Grid *nextGrid) {
    int size = currentGrid->size;

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            int neighbors = countAliveNeighbors(currentGrid, row, col);
            int state = currentGrid->cells[row][col];
            nextGrid->cells[row][col] = computeNextCellState(state, neighbors);
        }
    }
}

int runSimulation(Grid *currentGrid, int totalSteps, int dumpEachStep) {
    Grid *nextGrid = createGrid(currentGrid->size);
    if (!nextGrid) {
        return 0;
    }

    /* В режиме -d сохраняем также нулевую (исходную) итерацию */
    if (dumpEachStep && !saveGridToFile(currentGrid, 0)) {
        destroyGrid(nextGrid);
        return 0;
    }

    for (int step = 1; step <= totalSteps; ++step) {
        computeNextGeneration(currentGrid, nextGrid);

        /* Меняем указатели на матрицы клеток без копирования данных */
        int **tempCells = currentGrid->cells;
        currentGrid->cells = nextGrid->cells;
        nextGrid->cells = tempCells;

        if (dumpEachStep && !saveGridToFile(currentGrid, step)) {
            destroyGrid(nextGrid);
            return 0;
        }
    }

    /* Без флага -d записываем только итоговое состояние */
    if (!dumpEachStep && !saveGridToFile(currentGrid, totalSteps)) {
        destroyGrid(nextGrid);
        return 0;
    }

    destroyGrid(nextGrid);
    return 1;
}

