#include "adc.h"
#include <avr/io.h>
#include "common_macros.h"

void ADC_init(const ADC_ConfigType *Config_Ptr)
{
    /* Reference voltage */
    ADMUX = (Config_Ptr->ref_volt << 6);

    /* Enable ADC + set prescaler */
    ADCSRA = (1 << ADEN) | (Config_Ptr->prescaler);
}

uint16 ADC_readChannel(uint8 channel_num)
{
    /* Choose channel */
    ADMUX = (ADMUX & 0xE0) | (channel_num & 0x07);

    /* Start conversion */
    SET_BIT(ADCSRA, ADSC);

    /* Wait for conversion to finish */
    while (BIT_IS_CLEAR(ADCSRA, ADIF));

    /* Clear flag */
    SET_BIT(ADCSRA, ADIF);

    /* Return result */
    return ADC;
}
