#include "file_handler.h"

int saveCircuitToFile(const char *fileName, const Circuit *circuit)
{
    FILE *file;
    size_t i;

    if (!fileName || !circuit || circuit->count == 0 ||
        circuit->count > MAX_RESISTORS) return 0;

    file = fopen(fileName, "a");
    if (file == NULL) return 0;

    if (fprintf(file, "%s,%.6f,%zu",
                circuit->type == CIRCUIT_SERIES ? "SERIES" : "PARALLEL",
                circuit->voltage, circuit->count) < 0) {
        fclose(file);
        return 0;
    }

    for (i = 0; i < circuit->count; i++) {
        if (fprintf(file, ",%.6f", circuit->resistors[i]) < 0) {
            fclose(file);
            return 0;
        }
    }

    if (fprintf(file, ",%.6f,%.6f,%.6f\n",
                circuit->totalResistance, circuit->totalCurrent,
                circuit->totalPower) < 0) {
        fclose(file);
        return 0;
    }

    return fclose(file) == 0;
}

int showCircuitHistory(const char *fileName, FILE *output)
{
    FILE *file;
    char line[512];
    int count = 0;

    if (!fileName || !output) return -1;
    file = fopen(fileName, "r");
    if (file == NULL) return -1;

    while (fgets(line, sizeof line, file) != NULL) {
        if (fputs(line, output) == EOF) {
            fclose(file);
            return -1;
        }
        count++;
    }

    if (ferror(file)) {
        fclose(file);
        return -1;
    }
    if (fclose(file) != 0) return -1;
    return count;
}
