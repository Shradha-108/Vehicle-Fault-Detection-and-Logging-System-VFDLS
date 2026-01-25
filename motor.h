#ifndef MOTOR_H_
#define MOTOR_H_

#include <stdint.h>

/* Motor IDs */
#define MOTOR1  0
#define MOTOR2  1

/* --- عدّل البورت/بينز حسب توصيلك --- */
#define MOTOR1_IN1_PORT_ID  PORTB_ID
#define MOTOR1_IN1_PIN_ID   PIN0_ID
#define MOTOR1_IN2_PORT_ID  PORTB_ID
#define MOTOR1_IN2_PIN_ID   PIN1_ID

#define MOTOR2_IN1_PORT_ID  PORTB_ID
#define MOTOR2_IN1_PIN_ID   PIN4_ID
#define MOTOR2_IN2_PORT_ID  PORTB_ID
#define MOTOR2_IN2_PIN_ID   PIN5_ID

typedef enum {
    MOTOR_STOP = 0,
    MOTOR_CW,
    MOTOR_ACW
} Motor_StateType;

/* Function Prototypes */
void DC_Motor_Init(void);
void DC_Motor_Rotate(uint8_t motor_id, Motor_StateType state, uint8_t speed);
uint8_t DC_Motor_getState(uint8_t motor_id);

#endif /* MOTOR_H_ */
