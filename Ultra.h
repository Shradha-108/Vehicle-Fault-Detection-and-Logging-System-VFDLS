#ifndef ULTRA_H_
#define ULTRA_H_

#include "std_types.h"

/* تعريفات أساسية */
#define ULTRASONIC_TRIGGER_PORT_ID PORTD_ID
#define ULTRASONIC_TRIGGER_PIN_ID  PIN5_ID

#define Sound_Speed 0.0343f   // cm/us
#define Tick_Time   1.0e-6    // assuming F_CPU = 1MHz prescaler 8

/* المتغيرات العامة */


/* الدوال */
void Ultrasonic_init(void);
void Ultrasonic_Trigger(void);
void Ultrasonic_edgeProcessing(void);
uint16 Ultrasonic_readDistance(void);

#endif
