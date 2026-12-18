#ifndef SORTBENCH_INCLUDE_COMPARE_H_
#define SORTBENCH_INCLUDE_COMPARE_H_

// Тип компаратора. Сигнатура такая же, как требует qsort из stdlib.h:
// указатели на void, потому что qsort не знает тип элементов.
// Результат: < 0 если *first < *second, 0 если равны, > 0 если больше.
typedef int (*Comparator)(const void* first, const void* second);

// Компаратор для порядка по возрастанию (для массива int).
int CompareAscending(const void* first, const void* second);

#endif  // SORTBENCH_INCLUDE_COMPARE_H_
