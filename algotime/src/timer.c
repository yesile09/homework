#include "timer.h"

clock_t StartTimer(void)
{
    // clock() возвращает процессорное время программы в "тиках".
    return clock();
}

double StopTimer(clock_t start)
{
    clock_t end = clock();
    // Разность тиков делим на число тиков в секунде и получаем секунды.
    return (double)(end - start) / CLOCKS_PER_SEC;
}
