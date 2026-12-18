#include "life.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "field.h"
#include "output.h"

// Считает живых соседей клетки (до 8 штук).
static int CountNeighbours(const Field* field, int row, int column) {
  int count = 0;
  for (int rowShift = -1; rowShift <= 1; ++rowShift) {
    for (int columnShift = -1; columnShift <= 1; ++columnShift) {
      count += GetCell(field, row + rowShift, column + columnShift);
    }
  }
  return count - GetCell(field, row, column);
}

// Считает следующее поколение: читает current, записывает в next.
static void MakeStep(const Field* current, Field* next) {
  for (int row = 0; row < current->size; ++row) {
    for (int column = 0; column < current->size; ++column) {
      int isAlive = GetCell(current, row, column);
      int neighbours = CountNeighbours(current, row, column);
      int isAliveNext = neighbours == 3 || (isAlive && neighbours == 2);
      SetCell(next, row, column, isAliveNext);
    }
  }
}

void RunLife(int size, int aliveCount, int stepsCount, const char* path) {
  FILE* file = fopen(path, "w");
  Field* current = CreateField(size);
  Field* next = CreateField(size);
  srand(time(NULL));
  FillRandom(current, aliveCount);
  WriteIteration(file, current, 0);
  for (int iteration = 1; iteration <= stepsCount; ++iteration) {
    MakeStep(current, next);
    Field* temp = current;
    current = next;
    next = temp;
    WriteIteration(file, current, iteration);
  }
  DestroyField(current);
  DestroyField(next);
  fclose(file);
}