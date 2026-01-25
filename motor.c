#include "motor.h"
#include "gpio.h"
#include "pwm.h"
#include <util/delay.h>

/* حالات الموتورات محفوظة محليًا */
static Motor_StateType motor1_state = MOTOR_STOP;
static Motor_StateType motor2_state = MOTOR_STOP;

void DC_Motor_Init(void)
{
    /* إعداد الدبابيس كمخرجات */
    GPIO_setupPinDirection(MOTOR1_IN1_PORT_ID, MOTOR1_IN1_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(MOTOR1_IN2_PORT_ID, MOTOR1_IN2_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(MOTOR2_IN1_PORT_ID, MOTOR2_IN1_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(MOTOR2_IN2_PORT_ID, MOTOR2_IN2_PIN_ID, PIN_OUTPUT);

    GPIO_writePin(MOTOR1_IN1_PORT_ID, MOTOR1_IN1_PIN_ID, LOGIC_LOW);
    GPIO_writePin(MOTOR1_IN2_PORT_ID, MOTOR1_IN2_PIN_ID, LOGIC_LOW);
    GPIO_writePin(MOTOR2_IN1_PORT_ID, MOTOR2_IN1_PIN_ID, LOGIC_LOW);
    GPIO_writePin(MOTOR2_IN2_PORT_ID, MOTOR2_IN2_PIN_ID, LOGIC_LOW);

    /* تهيئة PWM - افترض وجود دوال PWM_init و PWM_setDutyCycle */
    PWM_ConfigType pwm0_cfg = { PWM_TIMER0, PWM_NON_INVERTING, PWM_F_CPU_64, 0 };
    PWM_init(&pwm0_cfg);

    PWM_ConfigType pwm2_cfg = { PWM_TIMER2, PWM_NON_INVERTING, PWM_F_CPU_64, 0 };
    PWM_init(&pwm2_cfg);
}

void DC_Motor_Rotate(uint8_t motor_id, Motor_StateType state, uint8_t speed)
{
    if (speed > 100) speed = 100;

    switch (motor_id)
    {
        case MOTOR1:
            motor1_state = state;
            if (state == MOTOR_CW)
            {
                GPIO_writePin(MOTOR1_IN1_PORT_ID, MOTOR1_IN1_PIN_ID, LOGIC_HIGH);
                GPIO_writePin(MOTOR1_IN2_PORT_ID, MOTOR1_IN2_PIN_ID, LOGIC_LOW);
                PWM_setDutyCycle(PWM_TIMER0, speed);
            }
            else if (state == MOTOR_ACW)
            {
                GPIO_writePin(MOTOR1_IN1_PORT_ID, MOTOR1_IN1_PIN_ID, LOGIC_LOW);
                GPIO_writePin(MOTOR1_IN2_PORT_ID, MOTOR1_IN2_PIN_ID, LOGIC_HIGH);
                PWM_setDutyCycle(PWM_TIMER0, speed);
            }
            else
            {
                PWM_setDutyCycle(PWM_TIMER0, 0);
                GPIO_writePin(MOTOR1_IN1_PORT_ID, MOTOR1_IN1_PIN_ID, LOGIC_LOW);
                GPIO_writePin(MOTOR1_IN2_PORT_ID, MOTOR1_IN2_PIN_ID, LOGIC_LOW);
            }
            break;

        case MOTOR2:
            motor2_state = state;
            if (state == MOTOR_CW)
            {
                GPIO_writePin(MOTOR2_IN1_PORT_ID, MOTOR2_IN1_PIN_ID, LOGIC_HIGH);
                GPIO_writePin(MOTOR2_IN2_PORT_ID, MOTOR2_IN2_PIN_ID, LOGIC_LOW);
                PWM_setDutyCycle(PWM_TIMER2, speed);
            }
            else if (state == MOTOR_ACW)
            {
                GPIO_writePin(MOTOR2_IN1_PORT_ID, MOTOR2_IN1_PIN_ID, LOGIC_LOW);
                GPIO_writePin(MOTOR2_IN2_PORT_ID, MOTOR2_IN2_PIN_ID, LOGIC_HIGH);
                PWM_setDutyCycle(PWM_TIMER2, speed);
            }
            else
            {
                PWM_setDutyCycle(PWM_TIMER2, 0);
                GPIO_writePin(MOTOR2_IN1_PORT_ID, MOTOR2_IN1_PIN_ID, LOGIC_LOW);
                GPIO_writePin(MOTOR2_IN2_PORT_ID, MOTOR2_IN2_PIN_ID, LOGIC_LOW);
            }
            break;
    }
}

uint8_t DC_Motor_getState(uint8_t motor_id)
{
    if (motor_id == MOTOR1) return (uint8_t)motor1_state;
    else if (motor_id == MOTOR2) return (uint8_t)motor2_state;
    return (uint8_t)MOTOR_STOP;
}
