# Simple Circuit Analyzer and Component Decoder

**Engineering domain:** Electrical and Electronics Engineering  
**Application language:** C (C11)  
**Automated test language:** C++ (GoogleTest)

## 1. Problem statement
Electronics students repeatedly calculate series and parallel resistor networks and interpret basic component markings. Manual calculations can cause arithmetic mistakes, and calculation results are not always kept for later review.

## 2. Proposed solution
A small command-line application that solves basic DC resistor circuits, decodes resistor/capacitor markings, stores solved calculations in a text history file, and creates a readable report for the latest calculation.

## 3. Features
1. Solve series and parallel resistor circuits (up to 10 resistors).
2. Display equivalent resistance, total current, total power and individual voltage/current values.
3. Decode four-band resistor colour codes.
4. Decode three-digit capacitor codes.
5. Save solved calculations in `data/circuit_history.txt`.
6. Display saved calculation history.
7. Generate `data/latest_report.txt`.

No circuit drawing, mixed networks, named circuit editor, or complicated file-management menu is included.

## 4. Functional requirements
- FR-01: Accept circuit type, positive supply voltage and 1–10 positive resistor values.
- FR-02: Calculate equivalent resistance, current and power.
- FR-03: Display individual voltage drops or branch currents.
- FR-04: Decode a four-band resistor code.
- FR-05: Decode a three-digit capacitor code.
- FR-06: Append each successful calculation to a text history file.
- FR-07: Display saved calculation history.
- FR-08: Generate a text report for the latest successful calculation.
- FR-09: Reject invalid user input and report file errors.

## 5. Architecture and modules
- `main.c`: menu, input and coordination only.
- `solver.c`: circuit calculations.
- `decoder.c`: resistor and capacitor code decoding.
- `file_handler.c`: append and display saved calculation history.
- `report.c`: create a readable report for the latest solved circuit.

The four implementation modules besides `main.c` are meaningful and correspond to actual application responsibilities.

## 6. Folder structure
```text
Simple_Circuit_Analyzer_Guideline_Ready/
|-- src/
|   |-- main.c
|   |-- solver.c
|   |-- decoder.c
|   |-- file_handler.c
|   `-- report.c
|-- include/
|   |-- solver.h
|   |-- decoder.h
|   |-- file_handler.h
|   `-- report.h
|-- tests/
|   `-- test_project.cpp
|-- data/
|   `-- README.txt
|-- docs/
|-- Makefile
|-- README.md
`-- .gitignore
```

## 7. C concepts used
Functions, structures, enumerations, arrays, pointers, strings, header guards, file handling, status codes, modular compilation and input validation.

## 8. Prerequisites
- GCC and GNU Make
- G++ with C++17 support
- GoogleTest development library (`gtest` and `gtest_main`)

On Debian/Ubuntu, install the compiler and GoogleTest development package using your institution-approved package manager (commonly `build-essential` and `libgtest-dev`). Some systems require building/installing GoogleTest after installing the package.

## 9. Build, run and test
```sh
make all
make run
make test
make clean
```

`make all` and `make run` require GCC and Make. `make test` additionally requires GoogleTest and G++.

## 10. Sample calculation
Input: series circuit, 12 V, R1 = 100 ohms, R2 = 200 ohms.

Output:
- Equivalent resistance = 300 ohms
- Total current = 0.04 A
- Total power = 0.48 W
- Voltage across R1 = 4 V
- Voltage across R2 = 8 V

## 11. Unit-testing summary
The GoogleTest file contains 12 tests across four test suites: solver, decoder, file history and report generation. It includes positive, negative and boundary tests. Run with `make test`.

## 12. Error handling
The program checks menu input, positive voltage/resistance, resistor count, circuit type, decoder input, null pointers and file open/read/write/close results. Functions return success/failure status values.

## 13. Known limitations
Only ideal DC series and parallel resistor circuits are supported. The history file is append-only and has no edit/delete/search feature. The report file is overwritten for each new successful calculation. Capacitor code exponent is limited to 0–6.

## 14. Future enhancements
Mixed series-parallel circuits, search/filter history and a graphical circuit view.

## 15. Student information
Name: Sonam Kumbhar
Roll number: 21
Division/batch: A
GitHub repository: [https://github.com/SonamKumbhar-hub/circuit-analyzer]


