#ifndef TASKS_H
#define TASKS_H
#include "calculator.h"
// Declares the menu input and calculator task functions - Joshua
void resistanceTask(CircuitCalculator& calculator);
void currentTask(CircuitCalculator& calculator);
void powerTask(CircuitCalculator& calculator);
void seriesTask(CircuitCalculator& calculator);
void parallelTask(CircuitCalculator& calculator);
void oscilloscopeTask();
int readMenuChoice();
#endif
