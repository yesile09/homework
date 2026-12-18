#include "field.h"

#include <stdlib.h>
Field* CreateField(int size)
{
    Field *field = (Field*)malloc(sizeof(Field));
    field->size = size;
    field->cells = calloc(size * size, sizeof(char));
    return field;
}
void DestroyField(Field *field)
{
    free(field->cells);
    free(field);
}
int GetCell(const Field *field, int row, int column)
{
    
    return field->cells[row * field->size + column];
}
void SetCell(Field* field, int row, int column, int value) {
  field->cells[row * field->size + column] = value;
}

void FillRandom(Field* field, int aliveCount) {
	int placedCount = 0;
	while (placedCount < aliveCount)
	{
		int index = rand() % (field->size * field->size);
    		if (field->cells[index] == 0) {
      			field->cells[index] = 1;
			++placedCount;
		}
	}
}
