// Smart Baby Stroller
// STM32 NUCLEO-L476RG
// Reading and Analyzing ADC outputs

#include "sensors.h"
#include "adc.h"
#include <./CMSIS/Device/ST/STM32L4xx/Include/stm32l476xx.h>

ADC_Init();

void Sensor_Status(){
    // while the sensors not receiving any reading,
        // board powers off
}

void Force_Sensor_Read(){
    // If the sensors are receiving a reading, and power is on
        // Read sensor value
        // Store sensor value in respective register
}

void Moisture_Sensor_Read(){
    // If the board is powered on, and the force sensors are being red,
        // Read sensor value
        // Store sensor value in respective register
}