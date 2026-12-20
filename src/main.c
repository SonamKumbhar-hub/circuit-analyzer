#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "solver.h"
#include "decoder.h"
#include "file_handler.h"
#include "report.h"

#define HISTORY_FILE "data/circuit_history.txt"
#define REPORT_FILE "data/latest_report.txt"

static int readDouble(const char *prompt, double *value)
{
    char line[100];
    char extra;
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    return sscanf(line, " %lf %c", value, &extra) == 1;
}

static int readInteger(const char *prompt, int *value)
{
    char line[100];
    char extra;
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    return sscanf(line, " %d %c", value, &extra) == 1;
}

static void solveCircuitMenu(void)
{
    Circuit circuit = {0};
    int type;
    int count;
    size_t i;

    printf("\n1. Series circuit\n2. Parallel circuit\n");
    if (!readInteger("Choose circuit type: ", &type) ||
        (type != CIRCUIT_SERIES && type != CIRCUIT_PARALLEL)) {
        printf("Invalid circuit type.\n");
        return;
    }
    circuit.type = (CircuitType)type;

    if (!readDouble("Supply voltage (V): ", &circuit.voltage) ||
        circuit.voltage <= 0.0) {
        printf("Voltage must be a positive number.\n");
        return;
    }

    if (!readInteger("Number of resistors (1 to 10): ", &count) ||
        count < 1 || count > MAX_RESISTORS) {
        printf("Enter a resistor count from 1 to 10.\n");
        return;
    }
    circuit.count = (size_t)count;

    for (i = 0; i < circuit.count; i++) {
        char prompt[64];
        snprintf(prompt, sizeof prompt, "Resistance R%zu (ohms): ", i + 1);
        if (!readDouble(prompt, &circuit.resistors[i]) ||
            circuit.resistors[i] <= 0.0) {
            printf("Resistance must be a positive number.\n");
            return;
        }
    }

    if (!solveCircuit(&circuit)) {
        printf("The circuit could not be solved. Check the entered values.\n");
        return;
    }

    printf("\n--- SOLVED VALUES ---\n");
    printf("Equivalent resistance: %.2f ohms\n", circuit.totalResistance);
    printf("Total current: %.4f A\n", circuit.totalCurrent);
    printf("Total power: %.4f W\n", circuit.totalPower);

    if (circuit.type == CIRCUIT_SERIES) {
        for (i = 0; i < circuit.count; i++) {
            printf("Voltage across R%zu: %.4f V\n",
                   i + 1, circuit.totalCurrent * circuit.resistors[i]);
        }
    } else {
        for (i = 0; i < circuit.count; i++) {
            printf("Current through R%zu: %.4f A\n",
                   i + 1, circuit.voltage / circuit.resistors[i]);
        }
    }

    if (!saveCircuitToFile(HISTORY_FILE, &circuit)) {
        printf("Warning: could not save circuit history.\n");
    } else {
        printf("Calculation saved to %s\n", HISTORY_FILE);
    }

    if (!generateCircuitReport(REPORT_FILE, &circuit)) {
        printf("Warning: could not create report file.\n");
    } else {
        printf("Report created at %s\n", REPORT_FILE);
    }
}

static void decodeMenu(void)
{
    int choice;
    printf("\n1. Resistor colour code\n2. Capacitor code\n");
    if (!readInteger("Choose decoder: ", &choice)) {
        printf("Invalid choice.\n");
        return;
    }

    if (choice == 1) {
        char band1[20], band2[20], multiplier[20], tolerance[20];
        ResistorValue result;
        printf("Enter band 1: "); if (scanf("%19s", band1) != 1) return;
        printf("Enter band 2: "); if (scanf("%19s", band2) != 1) return;
        printf("Enter multiplier band: "); if (scanf("%19s", multiplier) != 1) return;
        printf("Enter tolerance band: "); if (scanf("%19s", tolerance) != 1) return;
        if (decodeResistor(band1, band2, multiplier, tolerance, &result)) {
            printf("Resistance: %.2f ohms +/- %.2f%%\n",
                   result.ohms, result.tolerancePercent);
        } else {
            printf("Invalid resistor colour combination.\n");
        }
        while (getchar() != '\n') {}
    } else if (choice == 2) {
        char code[20];
        double value;
        printf("Enter three-digit capacitor code: ");
        if (scanf("%19s", code) != 1) return;
        if (decodeCapacitorCode(code, &value)) {
            printf("Capacitance: %.2f pF (%.2f nF)\n",
                   value, value / 1000.0);
        } else {
            printf("Invalid capacitor code.\n");
        }
        while (getchar() != '\n') {}
    } else {
        printf("Choose 1 or 2.\n");
    }
}

static void historyMenu(void)
{
    int result = showCircuitHistory(HISTORY_FILE, stdout);
    if (result < 0) {
        printf("No saved history found or the file could not be read.\n");
    } else if (result == 0) {
        printf("The history file is empty.\n");
    } else {
        printf("\nTotal saved calculations: %d\n", result);
    }
}

int main(void)
{
    int choice;
    do {
        printf("\n===== SIMPLE CIRCUIT ANALYZER =====\n");
        printf("1. Solve a resistor circuit\n");
        printf("2. Decode a component code\n");
        printf("3. View saved circuit history\n");
        printf("0. Exit\n");
        if (!readInteger("Enter choice: ", &choice)) {
            printf("Please enter a valid number.\n");
            continue;
        }

        switch (choice) {
            case 1: solveCircuitMenu(); break;
            case 2: decodeMenu(); break;
            case 3: historyMenu(); break;
            case 0: printf("Program ended.\n"); break;
            default: printf("Choose 0, 1, 2 or 3.\n");
        }
    } while (choice != 0);

    return 0;
}
