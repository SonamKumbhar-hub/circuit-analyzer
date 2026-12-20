#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <string>
#include "solver.h"
#include "decoder.h"
#include "file_handler.h"
#include "report.h"

TEST(SolverTests, CalculatesSeriesResistanceAndCurrent)
{
    Circuit c = {};
    c.type = CIRCUIT_SERIES; c.voltage = 12.0; c.count = 2;
    c.resistors[0] = 100.0; c.resistors[1] = 200.0;
    ASSERT_EQ(solveCircuit(&c), 1);
    EXPECT_NEAR(c.totalResistance, 300.0, 0.001);
    EXPECT_NEAR(c.totalCurrent, 0.04, 0.001);
}

TEST(SolverTests, CalculatesParallelResistance)
{
    Circuit c = {};
    c.type = CIRCUIT_PARALLEL; c.voltage = 12.0; c.count = 2;
    c.resistors[0] = 100.0; c.resistors[1] = 200.0;
    ASSERT_EQ(solveCircuit(&c), 1);
    EXPECT_NEAR(c.totalResistance, 66.6666667, 0.01);
}

TEST(SolverTests, RejectsNullPointer)
{
    EXPECT_EQ(solveCircuit(nullptr), 0);
}

TEST(SolverTests, RejectsZeroVoltage)
{
    Circuit c = {};
    c.type = CIRCUIT_SERIES; c.voltage = 0; c.count = 1; c.resistors[0] = 10;
    EXPECT_EQ(solveCircuit(&c), 0);
}

TEST(SolverTests, RejectsZeroResistance)
{
    Circuit c = {};
    c.type = CIRCUIT_SERIES; c.voltage = 5; c.count = 1; c.resistors[0] = 0;
    EXPECT_EQ(solveCircuit(&c), 0);
}

TEST(SolverTests, RejectsTooManyResistors)
{
    Circuit c = {};
    c.type = CIRCUIT_SERIES; c.voltage = 5; c.count = MAX_RESISTORS + 1;
    EXPECT_EQ(solveCircuit(&c), 0);
}

TEST(DecoderTests, DecodesRedVioletOrangeGold)
{
    ResistorValue value = {};
    ASSERT_EQ(decodeResistor("red", "violet", "orange", "gold", &value), 1);
    EXPECT_NEAR(value.ohms, 27000.0, 0.001);
    EXPECT_NEAR(value.tolerancePercent, 5.0, 0.001);
}

TEST(DecoderTests, AcceptsUppercaseColourNames)
{
    ResistorValue value = {};
    EXPECT_EQ(decodeResistor("RED", "VIOLET", "ORANGE", "GOLD", &value), 1);
}

TEST(DecoderTests, RejectsUnknownColour)
{
    ResistorValue value = {};
    EXPECT_EQ(decodeResistor("pink", "violet", "orange", "gold", &value), 0);
}

TEST(DecoderTests, DecodesCapacitor104)
{
    double value = 0;
    ASSERT_EQ(decodeCapacitorCode("104", &value), 1);
    EXPECT_NEAR(value, 100000.0, 0.001);
}

TEST(DecoderTests, RejectsInvalidCapacitorCharacters)
{
    double value = 0;
    EXPECT_EQ(decodeCapacitorCode("1A4", &value), 0);
}

TEST(FileHandlerTests, SavesAndDisplaysCircuitHistory)
{
    const char *path = "test_history.tmp";
    Circuit c = {};
    c.type = CIRCUIT_SERIES; c.voltage = 12; c.count = 1;
    c.resistors[0] = 100; c.totalResistance = 100;
    c.totalCurrent = 0.12; c.totalPower = 1.44;

    std::remove(path);
    ASSERT_EQ(saveCircuitToFile(path, &c), 1);
    FILE *output = std::tmpfile();
    ASSERT_NE(output, nullptr);
    EXPECT_EQ(showCircuitHistory(path, output), 1);
    std::fclose(output);
    std::remove(path);
}

TEST(ReportTests, CreatesReadableReport)
{
    const char *path = "test_report.tmp";
    Circuit c = {};
    c.type = CIRCUIT_SERIES; c.voltage = 12; c.count = 1;
    c.resistors[0] = 100; c.totalResistance = 100;
    c.totalCurrent = 0.12; c.totalPower = 1.44;

    std::remove(path);
    ASSERT_EQ(generateCircuitReport(path, &c), 1);
    std::ifstream input(path);
    ASSERT_TRUE(input.good());
    std::string contents((std::istreambuf_iterator<char>(input)),
                         std::istreambuf_iterator<char>());
    EXPECT_NE(contents.find("Equivalent resistance"), std::string::npos);
    input.close();
    std::remove(path);
}
