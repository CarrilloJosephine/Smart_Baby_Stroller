#ifndef TEMPERATURE_H
#define TEMPERATURE_H
#define V_OUT_H
#define V_REF_H

// FSR 402 force sensor variables
// Force sensor range between 0.2 - 20N
// up to 10M actuations / cycles (based on 4Hz sampling)
#define F_ACTUATION_H
#define HYSTERESIS_H
#define DRIFT_H         // drift over time = <5% log_10(time)

// Checks whether the sensors are receiving input -> goes to low power mode
void Sensor_Status();

// Read force sensor
void Force_Sensor_Read();

// Read moisture sensor
void Moisture_Sensor_Read();

// Detect force and moisture sensor fault
void Sensor_Fault();

// Timer function to periodically check sensor status here <--

// Calculate applied force
void Calculate_Force();


#endif

