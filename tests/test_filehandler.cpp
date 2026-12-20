#include <gtest/gtest.h>
#include <cstdio>
#include <cstring>

extern "C" {
#include "file_handler.h"
#include "solver.h"
}

// Test 1: Save a valid circuit
TEST(FileHandlerTest, SavesValidCircuit)
{
    const char *filename = "gtest_history_tmp.txt";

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

    int result = saveCircuitToFile(filename, &circuit);

    EXPECT_EQ(result, 1);

    std::remove(filename);
}

// Test 2: Save and display circuit history
TEST(FileHandlerTest, DisplaysSavedCircuitHistory)
{
    const char *filename = "gtest_history_tmp.txt";

    std::remove(filename);

    Circuit circuit = {};
    circuit.type = CIRCUIT_SERIES;
    circuit.voltage = 12.0;
    circuit.count = 1;
    circuit.resistors[0] = 100.0;
    circuit.totalResistance = 100.0;
    circuit.totalCurrent = 0.12;
    circuit.totalPower = 1.44;

    ASSERT_EQ(saveCircuitToFile(filename, &circuit), 1);

    FILE *output = tmpfile();
    ASSERT_NE(output, nullptr);

    int result = showCircuitHistory(filename, output);

    EXPECT_GT(result, 0);

    std::fclose(output);
    std::remove(filename);
}

// Test 3: Reject null circuit pointer
TEST(FileHandlerTest, RejectsNullCircuit)
{
    EXPECT_EQ(
        saveCircuitToFile("gtest_history_tmp.txt", nullptr),
        0
    );
}

// Test 4: Missing history file
TEST(FileHandlerTest, HandlesMissingHistoryFile)
{
    const char *filename = "file_that_does_not_exist.txt";

    std::remove(filename);

    FILE *output = tmpfile();
    ASSERT_NE(output, nullptr);

    EXPECT_EQ(showCircuitHistory(filename, output), -1);

    std::fclose(output);
}

// Test 5: Reject null output stream
TEST(FileHandlerTest, RejectsNullOutputStream)
{
    EXPECT_EQ(
        showCircuitHistory("gtest_history_tmp.txt", nullptr),
        -1
    );
}