#ifndef SORTBENCH_INCLUDE_ARRAY_H_
#define SORTBENCH_INCLUDE_ARRAY_H_

// Возвращает случайное целое число из отрезка [0, maxValue].
int RandomInRange(int maxValue);

// Создаёт в куче массив из count элементов, каждый элемент -- случайное
// число из [0, maxValue]. Возвращает указатель на массив (память нужно
// освободить через free) или NULL, если память выделить не удалось.
int* CreateRandomArray(int count, int maxValue);

#endif  // SORTBENCH_INCLUDE_ARRAY_H_
