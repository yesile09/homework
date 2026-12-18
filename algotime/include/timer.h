#ifndef SORTBENCH_INCLUDE_TIMER_H_
#define SORTBENCH_INCLUDE_TIMER_H_

#include <time.h>

// Запоминает текущее процессорное время (точка начала замера).
clock_t StartTimer(void);

// Возвращает, сколько секунд прошло с момента start.
double StopTimer(clock_t start);

#endif  // SORTBENCH_INCLUDE_TIMER_H_
