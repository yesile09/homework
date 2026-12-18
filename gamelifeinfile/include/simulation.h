#ifndef SIMULATION_H
#define SIMULATION_H

#include "grid.h"

/* Выполняет totalSteps ходов; при dumpEachStep != 0 пишет каждый шаг */
int runSimulation(Grid *currentGrid, int totalSteps, int dumpEachStep);

#endif /* SIMULATION_H */

