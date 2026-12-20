#include "decoder.h"
#include <ctype.h>
#include <string.h>

#define COLOUR_COUNT 10

static const char *COLOURS[COLOUR_COUNT] = {
    "black", "brown", "red", "orange", "yellow",
    "green", "blue", "violet", "grey", "white"
};

static int sameWord(const char *left, const char *right)
{
    while (*left && *right) {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return 0;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

static int colourDigit(const char *colour)
{
    int i;
    for (i = 0; i < COLOUR_COUNT; i++) {
        if (sameWord(colour, COLOURS[i])) return i;
    }
    return -1;
}

int decodeResistor(const char *band1, const char *band2,
                   const char *multiplier, const char *tolerance,
                   ResistorValue *result)
{
    static const double toleranceValues[COLOUR_COUNT] =
        {0.0, 1.0, 2.0, 0.0, 0.0, 0.5, 0.25, 0.1, 0.05, 0.0};
    int first;
    int second;
    int multiplierDigit;
    int toleranceDigit;
    double factor = 1.0;

    if (!band1 || !band2 || !multiplier || !tolerance || !result) return 0;

    first = colourDigit(band1);
    second = colourDigit(band2);
    multiplierDigit = colourDigit(multiplier);
    toleranceDigit = colourDigit(tolerance);

    if (first < 0 || second < 0) return 0;

    if (sameWord(multiplier, "gold")) {
        factor = 0.1;
    } else if (sameWord(multiplier, "silver")) {
        factor = 0.01;
    } else {
        int i;
        if (multiplierDigit < 0) return 0;
        for (i = 0; i < multiplierDigit; i++) factor *= 10.0;
    }

    if (sameWord(tolerance, "gold")) {
        result->tolerancePercent = 5.0;
    } else if (sameWord(tolerance, "silver")) {
        result->tolerancePercent = 10.0;
    } else {
        if (toleranceDigit < 0 || toleranceValues[toleranceDigit] == 0.0) {
            return 0;
        }
        result->tolerancePercent = toleranceValues[toleranceDigit];
    }

    result->ohms = (first * 10 + second) * factor;
    return 1;
}

int decodeCapacitorCode(const char *code, double *picofarads)
{
    int base;
    int exponent;
    int i;

    if (!code || !picofarads || strlen(code) != 3) return 0;
    for (i = 0; i < 3; i++) {
        if (!isdigit((unsigned char)code[i])) return 0;
    }

    base = (code[0] - '0') * 10 + (code[1] - '0');
    exponent = code[2] - '0';
    if (exponent > 6) return 0;

    *picofarads = (double)base;
    for (i = 0; i < exponent; i++) *picofarads *= 10.0;
    return 1;
}
