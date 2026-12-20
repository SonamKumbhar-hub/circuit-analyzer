#ifndef DECODER_H
#define DECODER_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    double ohms;
    double tolerancePercent;
} ResistorValue;

int decodeResistor(const char *band1, const char *band2,
                   const char *multiplier, const char *tolerance,
                   ResistorValue *result);

int decodeCapacitorCode(const char *code, double *picofarads);

#ifdef __cplusplus
}
#endif

#endif
