#ifndef ADC_H_
#define ADC_H_

#include "std_types.h"

typedef enum
{
    AREF,
    AVCC,
    RESERVED,
    INTERNAL_2_56
} ADC_ReferenceVolatge;

typedef enum
{
    F_CPU_2 = 1,
    F_CPU_4,
    F_CPU_8,
    F_CPU_16,
    F_CPU_32,
    F_CPU_64,
    F_CPU_128
} ADC_Prescaler;

typedef struct
{
    ADC_ReferenceVolatge ref_volt;
    ADC_Prescaler prescaler;
} ADC_ConfigType;

void ADC_init(const ADC_ConfigType *Config_Ptr);
uint16 ADC_readChannel(uint8 channel_num);

#endif
