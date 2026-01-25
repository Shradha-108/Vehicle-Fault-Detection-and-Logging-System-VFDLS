/***************************************************************
 * File Name: EEPROM.h
 * Description: Header file for External EEPROM Driver (AT24C16 or similar)
 ***************************************************************/\
#ifndef EXTERNAL_EEPROM_H_
#define EXTERNAL_EEPROM_H_

#include "std_types.h"

// تحديد حالة الدوال
#define ERROR 0
#define SUCCESS 1

/*
 * ملاحظة: في تطبيق حقيقي، يجب تعريف الإزاحات والـ IDs الخاصة بالـ GPIO
 * في ملف "gpio.h" للتأكد من استخدامها بشكل صحيح.
 * لكننا سنعتمد هنا فقط على استخدام درايفر I2C المحدث.
 */

/* Function Prototypes - تعريف الدوال */

// تهيئة درايفر EEPROM (يُهئ داخلياً TWI)
void EEPROM_init(void);

// كتابة بايت واحد في الـ EEPROM
uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data);

// قراءة بايت واحد من الـ EEPROM
uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data);

#endif /* EXTERNAL_EEPROM_H_ */
