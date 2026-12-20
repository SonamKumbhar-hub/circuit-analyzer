#ifndef SOLVER_H
#define SOLVER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_RESISTORS 10

typedef enum {
    CIRCUIT_SERIES = 1,
    CIRCUIT_PARALLEL = 2
} CircuitType;

typedef struct {
    CircuitType type;
    double voltage;
    size_t count;
    double resistors[MAX_RESISTORS];
    double totalResistance;
    double totalCurrent;
    double totalPower;
} Circuit;

/* Returns 1 on success and 0 when any input is invalid. */
int solveCircuit(Circuit *circuit);

#ifdef __cplusplus
}
#endif

#endif
