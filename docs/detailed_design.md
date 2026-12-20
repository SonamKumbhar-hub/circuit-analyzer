# Detailed Software Design

## Architecture
Five C modules are used: main, solver, decoder, file_handler and report. The main file coordinates; it does not contain the calculation, decoding, history or report implementation.

## Module specifications
| Module | Source/header | Public functions | Purpose |
|---|---|---|---|
| Solver | solver.c / solver.h | solveCircuit | Calculates equivalent resistance, current and power |
| Decoder | decoder.c / decoder.h | decodeResistor, decodeCapacitorCode | Decodes component markings |
| File handler | file_handler.c / file_handler.h | saveCircuitToFile, showCircuitHistory | Saves and displays history |
| Report | report.c / report.h | generateCircuitReport | Creates latest result report |
| Main | main.c | main | Menu and workflow coordination |

## Data design
Circuit contains CircuitType, voltage, count, up to MAX_RESISTORS resistor values and calculated outputs. ResistorValue contains ohms and tolerancePercent. MAX_RESISTORS is 10. Voltage/resistance must be positive; count must be 1–10.

## Function design
- solveCircuit(Circuit *): returns 1 on valid calculation, otherwise 0.
- decodeResistor(four colour strings, ResistorValue *): returns 1 on valid code, otherwise 0.
- decodeCapacitorCode(code, double *): returns 1 on valid three-digit code, otherwise 0.
- saveCircuitToFile(path, Circuit *): appends one record; returns 1 on success.
- showCircuitHistory(path, FILE *): prints records and returns count; -1 on file/output error.
- generateCircuitReport(path, Circuit *): creates latest report; returns 1 on success.

## File handling
`data/circuit_history.txt` is an append-only text file with one comma-separated record per successful calculation. `data/latest_report.txt` is overwritten after each successful solve. Files are opened with fopen; all open, write, read and close results are checked.

## Validation and errors
Reject invalid circuit type, non-positive voltage/resistance, resistor count outside 1–10, unknown colour, malformed capacitor code, null function arguments and file errors. Functions return status codes; main displays readable messages.

## Test plan
GoogleTest tests cover solver series/parallel and invalid cases, resistor/capacitor decoding, history file writing/reading, and report creation. Tests use temporary file names and remove them after use.

## Application flow
Start -> read menu -> validate choice -> call solver/decoder/history module -> display result/error -> on successful solve save history and write report -> repeat -> exit.
