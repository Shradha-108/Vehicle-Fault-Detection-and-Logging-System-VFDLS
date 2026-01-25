/*******************************************************
 * Module: I2C (TWI)
 * File Name: i2c.c
 * Description: Final stable version for ATmega32 @8MHz and M24C16
 *******************************************************/
#include "i2c.h"
#include "common_macros.h"
#include <avr/io.h>
#include <util/delay.h>

#ifndef F_CPU
#define F_CPU 8000000UL
#endif

void TWI_init(const TWI_ConfigType *Config_Ptr)
{
    if (Config_Ptr == NULL_PTR)
        return;

    /* Fixed config for 400kHz @ 8MHz */
    TWBR = 2;         // TWBR = 2 → ~400kHz SCL
    TWSR = 0x00;      // Prescaler = 1

    /* Set own address if provided (for slave use) */
    if (Config_Ptr->address)
        TWAR = (Config_Ptr->address << 1);
    else
        TWAR = 0xFE; // Default

    /* Enable TWI */
    TWCR = (1 << TWEN);

    /* Enable pull-up resistors for SDA/SCL (PC1, PC0) */
    PORTC |= (1 << PC1) | (1 << PC0);
}

TWI_Status TWI_start(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (BIT_IS_CLEAR(TWCR, TWINT));
    return (TWSR & 0xF8);
}

void TWI_stop(void)
{
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    _delay_ms(2); // Important for Proteus stability
}

TWI_Status TWI_writeByte(uint8 data)
{
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (BIT_IS_CLEAR(TWCR, TWINT));
    return (TWSR & 0xF8);
}

uint8 TWI_readByteWithACK(void)
{
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (BIT_IS_CLEAR(TWCR, TWINT));
    return TWDR;
}

uint8 TWI_readByteWithNACK(void)
{
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (BIT_IS_CLEAR(TWCR, TWINT));
    return TWDR;
}

uint8 TWI_getStatus(void)
{
    return (TWSR & 0xF8);
}
