#ifndef TIMER_H_
#define TIMER_H_

#include "std_types.h"

/*================== ENUMS ==================*/

/* Timer IDs */
typedef enum {
    TIMER0_ID,
    TIMER1_ID,
    TIMER2_ID
} Timer_ID;

/* Timer Modes */
typedef enum {
    TIMER_MODE_NORMAL,
    TIMER_MODE_CTC
} Timer_Mode;

/* Prescaler options */
typedef enum {
    TIMER_NO_CLOCK = 0,
    TIMER_PRESCALER_1,
    TIMER_PRESCALER_8,
    TIMER_PRESCALER_64,
    TIMER_PRESCALER_256,
    TIMER_PRESCALER_1024
} Timer_Prescaler;

/*================== CONFIG STRUCT ==================*/
typedef struct {
    Timer_ID id;
    Timer_Mode mode;
    Timer_Prescaler prescaler;
    uint16 initial_value;
    uint16 compare_value;
} Timer_ConfigType;

/*================== FUNCTION PROTOTYPES ==================*/
void TIMER_init(const Timer_ConfigType *Config_Ptr);
void TIMER_setCallback(void (*a_ptr)(void), Timer_ID id);
void TIMER_stop(Timer_ID id);
void TIMER_deInit(Timer_ID id);

#endif /* TIMER_H_ */
