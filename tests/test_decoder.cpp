#include <gtest/gtest.h>

extern "C" {
#include "decoder.h"
}

// Test 1: Valid resistor colour code
TEST(DecoderTest, DecodesValidResistor)
{
    ResistorValue result = {};

    int status = decodeResistor(
        "brown", "black", "red", "gold", &result
    );

    EXPECT_EQ(status, 1);
    EXPECT_DOUBLE_EQ(result.ohms, 1000.0);
    EXPECT_DOUBLE_EQ(result.tolerancePercent, 5.0);
}

// Test 2: Case-insensitive colour names
TEST(DecoderTest, AcceptsUppercaseColourNames)
{
    ResistorValue result = {};

    int status = decodeResistor(
        "BROWN", "BLACK", "RED", "GOLD", &result
    );

    EXPECT_EQ(status, 1);
    EXPECT_DOUBLE_EQ(result.ohms, 1000.0);
}

// Test 3: Invalid resistor colour
TEST(DecoderTest, RejectsInvalidColour)
{
    ResistorValue result = {};

    int status = decodeResistor(
        "pink", "black", "red", "gold", &result
    );

    EXPECT_EQ(status, 0);
}

// Test 4: Null pointer validation
TEST(DecoderTest, RejectsNullResistorArgument)
{
    EXPECT_EQ(
        decodeResistor("brown", "black", "red", "gold", nullptr),
        0
    );
}

// Test 5: Valid capacitor code
TEST(DecoderTest, DecodesCapacitorCode104)
{
    double capacitance = 0.0;

    int status = decodeCapacitorCode("104", &capacitance);

    EXPECT_EQ(status, 1);
    EXPECT_DOUBLE_EQ(capacitance, 100000.0);
}

// Test 6: Invalid capacitor code containing letters
TEST(DecoderTest, RejectsNonDigitCapacitorCode)
{
    double capacitance = 0.0;

    EXPECT_EQ(decodeCapacitorCode("1A4", &capacitance), 0);
}

// Test 7: Capacitor code with incorrect length
TEST(DecoderTest, RejectsWrongLengthCapacitorCode)
{
    double capacitance = 0.0;

    EXPECT_EQ(decodeCapacitorCode("1045", &capacitance), 0);
}

// Test 8: Capacitor exponent greater than 6
TEST(DecoderTest, RejectsInvalidCapacitorExponent)
{
    double capacitance = 0.0;

    EXPECT_EQ(decodeCapacitorCode("107", &capacitance), 0);
}