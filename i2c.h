/*******************************************************
 * Module: I2C (TWI)
 * File Name: i2c.h
 * Description: Header file for the I2C (TWI) driver (Configurable)
 *******************************************************/
#ifndef I2C_H_
#define I2C_H_

#include "std_types.h"

/* I2C Prescaler Options */
typedef enum {
    TWI_PRESCALER_1 = 0, // TWPS = 00
    TWI_PRESCALER_4 = 1, // TWPS = 01
    TWI_PRESCALER_16 = 2, // TWPS = 10
    TWI_PRESCALER_64 = 3  // TWPS = 11
} TWI_Prescaler;

/* I2C Status Codes (يتم إرجاعها من TWSR) */
typedef uint8 TWI_Status;
#define TWI_START              0x08  // تم إرسال Start Condition
#define TWI_REP_START          0x10  // تم إرسال Repeated Start Condition
#define TWI_MT_SLA_W_ACK       0x18  // تم إرسال عنوان الـ Slave للكتابة وتم استقبال ACK
#define TWI_MT_DATA_ACK        0x28  // تم إرسال بايت بيانات وتم استقبال ACK
#define TWI_MR_SLA_R_ACK       0x40  // تم إرسال عنوان الـ Slave للقراءة وتم استقبال ACK
#define TWI_MR_DATA_ACK        0x50  // تم استقبال بايت بيانات وتم إرسال ACK (للاستمرار)
#define TWI_MR_DATA_NACK       0x58  // تم استقبال بايت بيانات وتم إرسال NACK (لإنهاء القراءة)
// يتم إرجاع هذه القيمة في حالة فشل الاتصال
#define TWI_NO_INFO            0xF8


/* Common Speed Modes (للتسهيل في تمرير القيمة في الـ Config) */
#define TWI_100KBPS 100000UL // Standard Mode
#define TWI_400KBPS 400000UL // Fast Mode

/* Configuration Structure - هيكل التهيئة */
typedef struct {
    uint8 address;       /* عنوان العقدة (Own Address) إذا كان يعمل كـ Slave (0x00 إذا كان Master فقط) */
    uint32 bit_rate;     /* سرعة ساعة I2C المطلوبة بالهرتز (مثال: 100000 لـ 100KBPS) */
    // يمكن إضافة خيار Prescaler هنا، ولكننا سنقوم بحسابه تلقائيًا في .c لتكون التهيئة أسهل للمستخدم
} TWI_ConfigType;

/* Function Prototypes - تعريف الدوال */
void TWI_init(const TWI_ConfigType *Config_Ptr);
TWI_Status TWI_start(void);
void TWI_stop(void);
TWI_Status TWI_writeByte(uint8 data);
uint8 TWI_readByteWithACK(void);
uint8 TWI_readByteWithNACK(void);
uint8 TWI_getStatus(void);

#endif /* I2C_H_ */
