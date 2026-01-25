/***************************************************************
 *  Module: Switch Driver - Header File
 *  File Name: switch.h
 *  Description:
 *    Provides function prototypes and type definitions for switches.
 *
 *  Author: Ziad Hatem Ahmed Hamed
 ***************************************************************/

#ifndef SWITCH_H_
#define SWITCH_H_

#include "std_types.h"

/****************************************************************
 *                       Switch Pin Mapping
 ****************************************************************/

/* ---- Motor 1 ---- */
#define MOTOR1_FORWARD_SWITCH_PORT_ID   PORTC_ID
#define MOTOR1_FORWARD_SWITCH_PIN_ID    PIN2_ID

#define MOTOR1_REVERSE_SWITCH_PORT_ID   PORTC_ID
#define MOTOR1_REVERSE_SWITCH_PIN_ID    PIN3_ID

/* ---- Motor 2 ---- */
#define MOTOR2_FORWARD_SWITCH_PORT_ID   PORTC_ID
#define MOTOR2_FORWARD_SWITCH_PIN_ID    PIN4_ID

#define MOTOR2_REVERSE_SWITCH_PORT_ID   PORTC_ID
#define MOTOR2_REVERSE_SWITCH_PIN_ID    PIN5_ID


/****************************************************************
 *                       Type Definitions
 ****************************************************************/

typedef enum
{
    SWITCH_NOT_PRESSED = 0,
    SWITCH_PRESSED
} SwitchState;


/****************************************************************
 *                       Function Prototypes
 ****************************************************************/

void Switch_Init(uint8 port_id, uint8 pin_id);
SwitchState Switch_Read(uint8 port_id, uint8 pin_id);

#endif /* SWITCH_H_ */
