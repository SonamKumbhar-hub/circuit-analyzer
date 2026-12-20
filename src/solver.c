#include "solver.h"

int solveCircuit(Circuit *circuit)
{
    size_t i;
    double equivalent = 0.0;

    if (circuit == NULL || circuit->count == 0 ||
        circuit->count > MAX_RESISTORS || circuit->voltage <= 0.0) {
        return 0;
    }

    if (circuit->type == CIRCUIT_SERIES) {
        for (i = 0; i < circuit->count; i++) {
            if (circuit->resistors[i] <= 0.0) return 0;
            equivalent += circuit->resistors[i];
        }
    } else if (circuit->type == CIRCUIT_PARALLEL) {
        double reciprocalSum = 0.0;
        for (i = 0; i < circuit->count; i++) {
            if (circuit->resistors[i] <= 0.0) return 0;
            reciprocalSum += 1.0 / circuit->resistors[i];
        }
        if (reciprocalSum <= 0.0) return 0;
        equivalent = 1.0 / reciprocalSum;
    } else {
        return 0;
    }

    circuit->totalResistance = equivalent;
    circuit->totalCurrent = circuit->voltage / equivalent;
    circuit->totalPower = circuit->voltage * circuit->totalCurrent;
    return 1;
}
