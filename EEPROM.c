/***************************************************************
 * File: EEPROM.c
 * Description: External EEPROM Driver for M24C16 using I2C (TWI)
 ***************************************************************/
#include "i2c.h"
#include "EEPROM.h"
#include "common_macros.h"
#include <util/delay.h>

void EEPROM_init(void)
{
    TWI_ConfigType config = {0x00, 400000UL};
    TWI_init(&config);
}

uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data)
{
    if (TWI_start() != TWI_START)
        return ERROR;

    uint8 device_address = 0xA0 | ((u16addr & 0x0700) >> 7);

    if (TWI_writeByte(device_address) != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    if (TWI_writeByte((uint8)u16addr) != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    if (TWI_writeByte(u8data) != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    TWI_stop();
    _delay_ms(20); // Ensures EEPROM internal write cycle is done
    return SUCCESS;
}

uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data)
{
    if (TWI_start() != TWI_START)
        return ERROR;

    uint8 device_address = 0xA0 | ((u16addr & 0x0700) >> 7);

    if (TWI_writeByte(device_address) != TWI_MT_SLA_W_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    if (TWI_writeByte((uint8)u16addr) != TWI_MT_DATA_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    if (TWI_start() != TWI_REP_START)
    {
        TWI_stop();
        return ERROR;
    }

    if (TWI_writeByte(device_address | 1) != TWI_MR_SLA_R_ACK)
    {
        TWI_stop();
        return ERROR;
    }

    *u8data = TWI_readByteWithNACK();
    TWI_stop();
    return SUCCESS;
}
