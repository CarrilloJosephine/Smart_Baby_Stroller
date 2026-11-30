// Reads temperature from three TMP36 sensors using the STM32 ADC. Converts the analog voltage into temperature in Celsius.

#include "CMSIS/Device/ST/STM32L4xx/Include/stm32l476xx.h"
#include "sensors.h"
#include "stm32l476xx.h"
#include "adc.h"
#include "led.h"
#include "buzzer.h"
#include "temperature.h"


// Low / High temperature thesholds (ADC values)
int AWD_low_threshold = 819;
int AWD_high_threshold = 969;

// Initialize ADC1 and the temperature sensor pins
void ADC_Init(void)
{
    // Enable GPIOA, GPIOB, GPIOC and ADC clocks
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | 
                    RCC_AHB2ENR_GPIOBEN | 
                    RCC_AHB2ENR_GPIOCEN;
    RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN;

    // PA0, PA1, PA4, PB0, PC0, PC1, PC2, PC3, PC4 as analog inputs
    GPIOA->MODER |= (3U << 0 | 3U << 2 | 3U << 8);
    GPIOB->MODER |= (3U << 0) ;
    GPIOC->MODER |= (3U << 0 | 3U << 2 | 
                    3U << 4 | 3U << 6 | 3U < 8) ;

    // Disable pull-up and pull-down resistors for all pins listed above
    GPIOA->PUPDR &= ~((3U << 0) |
                      (3U << 2) |
                      (3U << 8));
    GPIOB->PUPDR &= ~(3U << 0);
    GPIOC->PUPDR &= ~(3U << 0 | 3U << 2 | 
                    3U << 4 | 3U << 6 | 3U < 8);

    // Connect all analog pins to ADC
    GPIOA->ASCR |= (1U << 0 | 1U << 1 | 1U << 4);
    GPIOB->ASCR |= (1U << 0 );
    GPIOC->ASCR |= (1U << 0 | 1U << 1 | 1U << 2|
                     1U << 3 | 1U << 4);

    // Select ADC clock
    ADC123_COMMON->CCR &= ~ADC_CCR_CKMODE;
    ADC123_COMMON->CCR |= (1U << ADC_CCR_CKMODE_Pos);

    // Exit deep power-down mode
    ADC1->CR &= ~ADC_CR_DEEPPWD;

    // Enable ADC voltage regulator
    ADC1->CR |= ADC_CR_ADVREGEN;

    // Wait for regulator startup
    for (volatile uint32_t i = 0; i < 1000; i++)
    {
    }

    // Calibrate ADC
    ADC1->CR |= ADC_CR_ADCAL;

    while (ADC1->CR & ADC_CR_ADCAL)
    {
    }

    // Clear ADC ready flag
    ADC1->ISR |= ADC_ISR_ADRDY;

    // Enable ADC
    ADC1->CR |= ADC_CR_ADEN;

    while (!(ADC1->ISR & ADC_ISR_ADRDY))
    {
    }

    // Use 12-bit resolution
    ADC1->CFGR &= ~ADC_CFGR_RES;

    // One conversion at a time
    ADC1->SQR1 &= ~ADC_SQR1_L;

    // Longer sampling time for stability
    ADC1->SMPR1 |= (7U << 15) |
                   (7U << 18) |
                   (7U << 27);
}

// Set priority for ADC1, ADC2, and ADC3
void ADC_NVIC_Init(){

    // Set ADc1/2 Priority and enable interrupt lines for ADC1 and TIM6
    NVIC_SetPriority(ADC1_2_IRQn,2);
    NVIC_EnableIRQ(ADC1_2_IRQn);
    NVIC_EnableIRQ(TIM6_IRQn);
}

// Read one temperature sensor
uint16_t ADC_Read(uint8_t sensor)
{
    uint32_t channel;

    if (sensor == 1)
    {
        channel = 5;   // PA0
    }
    else if (sensor == 2)
    {
        channel = 6;   // PA1
    }
    else if (sensor == 3)
    {
        channel = 9;   // PA4
    }
    else
    {
        return 0;
    }

    // Select ADC channel
    ADC1->SQR1 &= ~ADC_SQR1_SQ1;
    ADC1->SQR1 |= (channel << ADC_SQR1_SQ1_Pos);

    // Start conversion
    ADC1->CR |= ADC_CR_ADSTART;

    // Wait for conversion
    while (!(ADC1->ISR & ADC_ISR_EOC))
    {
    }

    // Return the ADC result
    return (uint16_t)ADC1->DR;
}

// ADC1 interrupt handler
void ADC1_IRQHandler(void){

    if (ADC1->ISR & ADC_ISR_AWD1)
    {
        // Clear AWD1 W1C flag
        ADC1->ISR = ADC_ISR_AWD1;

        // Read current value in ADC1
        uint16_t curr_val = (uint16_t)ADC1->DR;

        // If ADC value is high_threshold -> lED & high buzzer
        if (curr_val >= AWD_high_threshold)
        {

        // Trigger external LED and Buzzer
        LED_Red();
        Buzzer_Fast();

        }

        // if ADC value is low_threshold -> LED & low buzzer
        else if (curr_val <= AWD_low_threshold)
        {
        
        // Trigger external LED and Buzzer
        LED_Blue();
        Buzzer_Slow();

        }

    // Store read value in array

    }
}


// Set up high and low threshlods for ADC to read
void ADC_Watchdog_Init(){

    // Enable AWD1 monitoring for regular ADC group
    // Configure AWD1 to monitor channel 5
    ADC1->CFGR |= ADC_CFGR_AWD1EN;       
    ADC1->CFGR |= ADC_CFGR_AWD1SGL;                 // Note: use this line to monitor single channel (5) or all                   
    ADC1->CFGR |= (5U << ADC_CFGR_AWD1CH_Pos);              

    // Enable AWD1 interrupt
    ADC1->IER |= ADC_IER_AWD1IE_Msk;
    
    // Clear before assigning AWD1 thresholds
    ADC1->TR1 &= ~ADC_TR1_LT1_Msk;
    ADC1->TR1 &= ~ADC_TR1_HT1_Msk;

    // Assing low and high thresholds for AWD1 here
    ADC1->TR1 |= (AWD_low_threshold << ADC_TR1_LT1_Pos);   
    ADC1->TR1 |= (AWD_high_threshold << ADC_TR1_HT1_Pos);

    // Note: for AWD1 monitor all channels or single channel 5?
    
}

// (TIM6 -> 16 bit periodic ADC sampling)
void TIM6_Init(){

    // Enable TIM6 peripheral clock
    RCC->APB1ENR1 |= RCC_APB1ENR1_TIM6EN;
    
    // Assign TIM6 to be clock source for ADC1?


}

// Set up TIM6 interrupt Handler
void TIM6_DAC_IRQHandler(){

    // While interrupt flag pending (UIF ==1)
    if (TIM6->SR == TIM_SR_UIF){
        // generate interrupt event --> ADC

        // Clear update flag
        TIM6->SR &= ~TIM_SR_UIF;

        // Re-initialize timer and update registers
        TIM6->EGR |= TIM_EGR_UG;
        TIM6->CR1 |= TIM_CR1_CEN;
    }
}


// Convert ADC reading to Celsius
float ADC_ReadTemperature(uint8_t sensor)
{
    uint16_t value;
    float voltage;
    float temperature;

    value = ADC_Read(sensor);

    // Convert ADC value to voltage (note 12 bit resolution) <-- built in function in temperature.c
    voltage = ((float)value * 3.3f) / 4095.0f;     // potential error: data type declaration in temperature.c\.h

    // TMP36 temperature formula
    temperature = Calculate_Temp(voltage);

    return temperature;
}