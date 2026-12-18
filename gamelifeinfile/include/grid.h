#ifndef GRID_H
#define GRID_H

/* Структура для хранения состояния игрового поля */
typedef struct {
    int size;
    int **cells;
} Grid;

/* Выделяет память под поле size x size и заполняет его нулями */
Grid *createGrid(int size);

/* Освобождает всю динамическую память, занятую полем */
void destroyGrid(Grid *grid);

#endif /* GRID_H */

