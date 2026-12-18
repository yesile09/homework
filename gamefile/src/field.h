#ifndef FIELD_H
#define FIELD_H

// Квадратное поле size*size, клетки по строкам: 1 - жизнь, 0 - пусто.
typedef struct
{
    int size;
    char *cells;
} Field;

// Создаёт пустое поле.
Field* CreateField(int size);

// Освобождает память поля.
void DestroyField(Field *field);

// Возвращает клетку; за границей поля возвращает 0.
int GetCell(const Field *field, int row, int column);

// Записывает value в клетку (row, column).
void SetCell(Field *field, int row, int column, int value);

// Случайно ставит ровно aliveCount живых клеток на пустое поле.
void FillRandom(Field *field, int aliveCount);
#endif