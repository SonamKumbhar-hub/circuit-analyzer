#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <stdio.h>
#include "solver.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Appends one solved circuit record to a text file. */
int saveCircuitToFile(const char *fileName, const Circuit *circuit);

/* Prints saved records and returns their count; -1 indicates a file error. */
int showCircuitHistory(const char *fileName, FILE *output);

#ifdef __cplusplus
}
#endif

#endif
