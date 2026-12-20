#include <gtest/gtest.h>
#include <cstdio>

extern "C" {
#include "report.h"
#include "solver.h"
}

// Test 1: Generate a valid circuit report
TEST(ReportTest, GeneratesValidReport)
{
    const char *filename = "gtest_report_tmp.txt";

    std::remove(filename);

    Circuit circuit = {};

    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 12.0;
    circuit.count = 2;

    circuit.resistors[0] = 100.0;
    circuit.resistors[1] = 200.0;

    circuit.totalResistance = 300.0;
    circuit.totalCurrent = 0.04;
    circuit.totalPower = 0.48;

    int result = generateCircuitReport(filename, &circuit);

    EXPECT_EQ(result, 1);

    FILE *file = std::fopen(filename, "r");

    ASSERT_NE(file, nullptr);

    std::fseek(file, 0, SEEK_END);

    long fileSize = std::ftell(file);

    EXPECT_GT(fileSize, 0);

    std::fclose(file);
    std::remove(filename);
}

// Test 2: Reject null circuit pointer
TEST(ReportTest, RejectsNullCircuit)
{
    EXPECT_EQ(
        generateCircuitReport("gtest_report_tmp.txt", nullptr),
        0
    );
}

// Test 3: Reject invalid resistor count
TEST(ReportTest, RejectsInvalidResistorCount)
{
    Circuit circuit = {};

    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 12.0;
    circuit.count = 0;

    EXPECT_EQ(
        generateCircuitReport("gtest_report_tmp.txt", &circuit),
        0
    );
}