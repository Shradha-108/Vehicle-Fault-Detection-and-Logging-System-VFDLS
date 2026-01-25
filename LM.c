/***************************************************************
 *  Module: LM35 Temperature Sensor Driver - Source File
 *  File Name: lm.c
 *  Description:
 *    This source file implements the function to read temperature
 *    values from the LM35 sensor. It uses ADC to get analog reading
 *    and converts it to Celsius.
 *
 *  Author: Ziad Hatem Ahmed Hamed
 ***************************************************************/

#include "LM.h"

void LM35_init(void)
{
    /* مفيش إعدادات خاصة بالـ LM35، هو مجرد موصل على ADC */
}

uint16 LM35_getTemperature(void)
{
    uint16 adc_value = ADC_readChannel(LM35_SENSOR_CHANNEL_ID);


    uint16 temp = (uint32)adc_value * ADC_REF_VOLT_VALUE * 1000 / (ADC_MAXIMUM_VALUE * LM35_mV_PER_DEGREE);

    return temp;
}

