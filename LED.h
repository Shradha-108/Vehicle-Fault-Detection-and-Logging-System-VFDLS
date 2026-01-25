/***************************************************************
 *  Module: LED Driver - Header File
 *  File Name: LED.h
 *  Description:
 *    This header file contains macros and function prototypes
 *    for controlling LEDs connected to the microcontroller.
 *    Allows turning ON/OFF specific LEDs and initializing
 *    LED control pins as output.
 *
 *  Author: Ziad Hatem Ahmed Hamed
 ***************************************************************/

#ifndef LED_H_
#define LED_H_

#include "std_types.h"
#include "common_macros.h"
#include <avr/io.h>
#define LED_PORT        PORTB
#define LED_PORT_DIR    DDRB

#define LED_RED_PIN     PB5
#define LED_GREEN_PIN   PB6
#define LED_BLUE_PIN    PB7

/*******************************************************************************
 *                                Types & Config                               *
 *******************************************************************************/

/* LED IDs */
typedef enum
{
    LED_RED,
    LED_GREEN,
    LED_BLUE
} LED_ID;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/


void LEDS_init(void);

/* Turn ON specific LED */
void LED_on(LED_ID id);

/* Turn OFF specific LED */
void LED_off(LED_ID id);

#endif /* LED_H_ */
