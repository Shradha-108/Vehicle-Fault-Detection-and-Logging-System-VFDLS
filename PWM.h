#ifndef PWM_H_
#define PWM_H_

#include "std_types.h"

/*******************************************************************************
 *                               Definitions                                  *
 *******************************************************************************/
typedef enum {
    PWM_TIMER0,
	PWM_TIMER1,
    PWM_TIMER2
} PWM_TimerIdType;

typedef enum {
    PWM_NON_INVERTING,
    PWM_INVERTING
} PWM_ModeType;

typedef enum {
    PWM_NO_CLOCK = 0,
    PWM_F_CPU_1,
    PWM_F_CPU_8,
    PWM_F_CPU_64,
    PWM_F_CPU_256,
    PWM_F_CPU_1024
} PWM_PrescalerType;

/*******************************************************************************
 *                               Structs                                       *
 *******************************************************************************/
typedef struct {
    PWM_TimerIdType timer_id;     /* Timer selection */
    PWM_ModeType mode;            /* PWM mode (inverting / non-inverting) */
    PWM_PrescalerType prescaler;  /* PWM frequency control */
    uint8 duty_cycle;             /* Duty cycle (0–100%) */
} PWM_ConfigType;

/*******************************************************************************
 *                               Functions Prototypes                          *
 *******************************************************************************/
void PWM_init(const PWM_ConfigType *Config_Ptr);
void PWM_setDutyCycle(PWM_TimerIdType timer_id, uint8 duty_cycle);
void PWM_stop(PWM_TimerIdType timer_id);
void PWM_deinit(PWM_TimerIdType timer_id);

#endif /* PWM_H_ */
