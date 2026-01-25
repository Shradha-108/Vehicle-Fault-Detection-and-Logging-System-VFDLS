/***************************************************************
 *  Module: LED Driver - Source File
 *  File Name: LED.c
 *  Description:
 *    This source file implements functions to control LEDs
 *    using GPIO pins. It allows initialization of LED pins
 *    and turning ON or OFF individual LEDs (e.g., red, green, blue).
 *
 *  Author: Ziad Hatem Ahmed Hamed
 ***************************************************************/

#include "LED.h"
#include <avr/io.h>
#include "common_macros.h"

void LEDS_init(void)
{
    /* Set pins as output */
    SET_BIT(LED_PORT_DIR, LED_RED_PIN);
    SET_BIT(LED_PORT_DIR, LED_GREEN_PIN);
    SET_BIT(LED_PORT_DIR, LED_BLUE_PIN);

    /* Initially all LEDs OFF */
    CLEAR_BIT(LED_PORT, LED_RED_PIN);
    CLEAR_BIT(LED_PORT, LED_GREEN_PIN);
    CLEAR_BIT(LED_PORT, LED_BLUE_PIN);
}

void LED_on(LED_ID id)
{
    switch(id)
    {
        case LED_RED:   SET_BIT(LED_PORT, LED_RED_PIN);   break;
        case LED_GREEN: SET_BIT(LED_PORT, LED_GREEN_PIN); break;
        case LED_BLUE:  SET_BIT(LED_PORT, LED_BLUE_PIN);  break;
    }
}

void LED_off(LED_ID id)
{
    switch(id)
    {
        case LED_RED:   CLEAR_BIT(LED_PORT, LED_RED_PIN);   break;
        case LED_GREEN: CLEAR_BIT(LED_PORT, LED_GREEN_PIN); break;
        case LED_BLUE:  CLEAR_BIT(LED_PORT, LED_BLUE_PIN);  break;
    }
}
