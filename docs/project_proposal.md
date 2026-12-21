# Project Proposal

## Project title
Simple Circuit Analyzer and Component Decoder

## Student information
Name: [Sonam kumbhar] | Roll number:[21] | Division/batch: [A] | GitHub: [https://github.com/SonamKumbhar-hub/circuit-analyzer]

## Engineering scenario
In an electronics teaching laboratory, students calculate simple resistor circuits and identify passive component values. Repeating calculations manually can lead to mistakes, and students may want to review earlier calculations.

## Problem statement
Students need a small tool to calculate series/parallel resistor networks and decode common resistor/capacitor markings. A useful solution should also retain calculation history and create a readable result report.

## Proposed solution
A modular C command-line program with a circuit solver, component decoder, text-file history and automatic latest-calculation report.

## Target users
Electronics students and laboratory demonstrators.

## Scope
In scope: series/parallel solving, resistor and capacitor decoding, saving/viewing history, latest report, input validation.
Out of scope: mixed networks, circuit drawing, editing/deleting records, AC analysis and GUI.

## Functional requirements
FR-01 input circuit details; FR-02 calculate results; FR-03 show individual drops/currents; FR-04 resistor decoder; FR-05 capacitor decoder; FR-06 save history; FR-07 view history; FR-08 generate report; FR-09 reject invalid input.

## Non-functional requirements
Readable modular code, C11, warning-free compilation, checked file operations, automated gTest tests, Makefile build, documentation and Git version control.

## Initial modules
main, solver, decoder, file_handler, report.

## Initial architecture
User -> main/menu -> solver or decoder -> calculated/decoded result.
Successful solver result -> file_handler (history) and report (latest report).
File history -> main (history display).

## Workflow
Start -> menu -> choose solve/decode/view history/exit -> validate input -> call module -> display result/error -> save/report after successful solve -> menu -> exit.

## Planned C concepts
Structures and enums represent circuit data and type; arrays hold resistor values; functions separate tasks; pointers return calculated results; strings handle colour names; file functions persist history/report; status values report success/failure.
