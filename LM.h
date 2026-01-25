/***************************************************************
 *  Module: LM35 Temperature Sensor Driver - Header File
 *  File Name: lm.h
 *  Description:
 *    This header file contains the function prototypes to read
 *    temperature from the LM35 analog temperature sensor using ADC.
 *
 *  Author: Ziad Hatem Ahmed Hamed
 ***************************************************************/

#ifndef LM35_H_
#define LM35_H_

#include "std_types.h"
#include "ADC.h"

#define LM35_SENSOR_CHANNEL_ID    1

#define ADC_REF_VOLT_VALUE        5
#define ADC_MAXIMUM_VALUE         1023
#define LM35_mV_PER_DEGREE        10


void LM35_init(void);
uint16 LM35_getTemperature(void);

#endif /* LM35_H_ */
