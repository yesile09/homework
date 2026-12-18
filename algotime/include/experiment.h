#ifndef SORTBENCH_INCLUDE_EXPERIMENT_H_
#define SORTBENCH_INCLUDE_EXPERIMENT_H_

// Входные параметры программы.
typedef struct
{
    int count;     // N: число элементов массива
    int repeats;   // K: сколько раз искать случайное число
    int maxValue;  // M: максимальное значение элемента
} Params;

// Результаты замеров.
typedef struct
{
    double linearSeconds;  // K линейных поисков в неотсортированном массиве
    double sortSeconds;    // быстрая сортировка
    double binarySeconds;  // K бинарных поисков в отсортированном массиве
    int linearFound;       // сколько ключей нашёл линейный поиск
    int binaryFound;       // сколько ключей нашёл бинарный поиск
} Results;

// Выполняет пункты а), б), в) задания. Возвращает 1 при успехе,
// 0 если не удалось выделить память.
int RunExperiment(const Params* params, Results* results);

#endif  // SORTBENCH_INCLUDE_EXPERIMENT_H_
