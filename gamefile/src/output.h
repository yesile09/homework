#ifndef LIFE_OUTPUT_H_
#define LIFE_OUTPUT_H_

#include <stdio.h>

#include "field.h"

// Пишет в file строку, поле и пустую строку.
void WriteIteration(FILE* file, const Field* field, int iteration);

#endif