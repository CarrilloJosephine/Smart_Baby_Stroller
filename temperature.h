// Declares the functions used to calculate temperature readings from three sensors and determine the temperature state.

// TMP36 variables
#ifndef TEMPERATURE_H
#define TEMPERATURE_H
#define V_OUT_H

//originally <cstdint>
#include <stdint.h>

// Formula for determining 12-bit resolution ADC output value
float ADC_Value(float V_out, float V_Ref);

// Calculate temperature based off a given input
float Calculate_Temp(float V_out);

// Calculate the average temperature
float Temperature_Average(float t1, float t2, float t3);

// Find the highest temperature
float Temperature_Max(float t1, float t2, float t3);

// Find the lowest temperature
float Temperature_Min(float t1, float t2, float t3);

// Determine the temperature state
int Temperature_State(float temperature);

#endif
