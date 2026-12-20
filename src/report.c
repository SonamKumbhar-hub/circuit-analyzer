#include "report.h"
#include <stdio.h>

int generateCircuitReport(const char *fileName, const Circuit *circuit)
{
    FILE *file;
    size_t i;

    if (!fileName || !circuit || circuit->count == 0 ||
        circuit->count > MAX_RESISTORS) return 0;

    file = fopen(fileName, "w");
    if (file == NULL) return 0;

    if (fprintf(file, "SIMPLE CIRCUIT ANALYZER REPORT\n") < 0 ||
        fprintf(file, "Circuit type: %s\n",
                circuit->type == CIRCUIT_SERIES ? "Series" : "Parallel") < 0 ||
        fprintf(file, "Supply voltage: %.2f V\n", circuit->voltage) < 0 ||
        fprintf(file, "Number of resistors: %zu\n", circuit->count) < 0) {
        fclose(file);
        return 0;
    }

    for (i = 0; i < circuit->count; i++) {
        if (fprintf(file, "R%zu: %.2f ohms\n",
                    i + 1, circuit->resistors[i]) < 0) {
            fclose(file);
            return 0;
        }
    }

    if (fprintf(file, "Equivalent resistance: %.2f ohms\n",
                circuit->totalResistance) < 0 ||
        fprintf(file, "Total current: %.4f A\n",
                circuit->totalCurrent) < 0 ||
        fprintf(file, "Total power: %.4f W\n",
                circuit->totalPower) < 0) {
        fclose(file);
        return 0;
    }

    return fclose(file) == 0;
}
