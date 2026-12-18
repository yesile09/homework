#include "output.h"

void WriteIteration(FILE* file, const Field* field, int iteration) {
  fprintf(file, "iter %d\n", iteration);
  for (int row = 0; row < field->size; ++row) {
    for (int column = 0; column < field->size; ++column) {
      fprintf(file, "%d", GetCell(field, row, column));
    }
    fprintf(file, "\n");
  }
  fprintf(file, "\n");
}