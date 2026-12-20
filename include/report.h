#ifndef REPORT_H
#define REPORT_H

#include "solver.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Creates a readable text report for one solved circuit. */
int generateCircuitReport(const char *fileName, const Circuit *circuit);

#ifdef __cplusplus
}
#endif

#endif
