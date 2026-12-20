#include <gtest/gtest.h>

extern "C" {
#include "solver.h"
}

// Test 1: Series circuit calculation
TEST(SolverTest, SeriesResistanceAndCurrent)
{
    Circuit circuit = {};

    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 12.0;
    circuit.count = 3;

    circuit.resistors[0] = 100.0;
    circuit.resistors[1] = 200.0;
    circuit.resistors[2] = 300.0;

    int result = solveCircuit(&circuit);

    EXPECT_EQ(result, 1);
    EXPECT_DOUBLE_EQ(circuit.totalResistance, 600.0);
    EXPECT_NEAR(circuit.totalCurrent, 0.02, 0.0001);
    EXPECT_NEAR(circuit.totalPower, 0.24, 0.0001);
}

// Test 2: Parallel circuit calculation
TEST(SolverTest, ParallelResistance)
{
    Circuit circuit = {};

    circuit.type = CIRCUIT_PARALLEL;
    circuit.voltage = 10.0;
    circuit.count = 2;

    circuit.resistors[0] = 100.0;
    circuit.resistors[1] = 100.0;

    int result = solveCircuit(&circuit);

    EXPECT_EQ(result, 1);
    EXPECT_DOUBLE_EQ(circuit.totalResistance, 50.0);
    EXPECT_NEAR(circuit.totalCurrent, 0.2, 0.0001);
}

// Test 3: Null pointer validation
TEST(SolverTest, RejectsNullPointer)
{
    EXPECT_EQ(solveCircuit(nullptr), 0);
}

// Test 4: Zero voltage validation
TEST(SolverTest, RejectsZeroVoltage)
{
    Circuit circuit = {};

    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 0.0;
    circuit.count = 1;
    circuit.resistors[0] = 100.0;

    EXPECT_EQ(solveCircuit(&circuit), 0);
}

// Test 5: Zero resistance validation
TEST(SolverTest, RejectsZeroResistance)
{
    Circuit circuit = {};

    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 12.0;
    circuit.count = 1;
    circuit.resistors[0] = 0.0;

    EXPECT_EQ(solveCircuit(&circuit), 0);
}

// Test 6: Too many resistors
TEST(SolverTest, RejectsTooManyResistors)
{
    Circuit circuit = {};

    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 12.0;
    circuit.count = MAX_RESISTORS + 1;

    EXPECT_EQ(solveCircuit(&circuit), 0);
}