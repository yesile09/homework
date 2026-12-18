#ifndef FILE_IO_H
#define FILE_IO_H

#include "grid.h"

/* Загружает размер и стартовое состояние поля из файла filename */
Grid *loadGridFromFile(const char *filename);

/* Сохраняет состояние поля в файл вида output_<iteration>.txt */
int saveGridToFile(const Grid *grid, int iteration);

#endif /* FILE_IO_H */


