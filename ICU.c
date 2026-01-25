/******************************************************************************
 *
 * Module: ICU
 *
 * File Name: icu.c
 *
 * Description: Source file for the AVR ICU driver (clean version)
 *
 * Author: Ziad Hatem Ahmed Hamed
 *
 *******************************************************************************/

#include "icu.h"
#include "common_macros.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/

/* Global variable to hold the address of the call back function */
static volatile void (*g_callBackPtr)(void) = NULL_PTR;

/*******************************************************************************
 *                       Interrupt Service Routine                             *
 *******************************************************************************/
ISR(TIMER1_CAPT_vect)
{
    if (g_callBackPtr != NULL_PTR)
    {
        (*g_callBackPtr)(); /* Call the Call Back function */
    }
}

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

void ICU_init(const ICU_ConfigType *Config_Ptr)
{
    /* Configure ICP1/PD6 as input pin */
    DDRD &= ~(1 << PD6);

    /* Timer1 Normal Mode with FOC bits set */
    TCCR1A = (1 << FOC1A) | (1 << FOC1B);

    /* Set initial edge detection and clock source */
    TCCR1B = (TCCR1B & 0x07) | (Config_Ptr->clock & 0x07); // set prescaler
    if (Config_Ptr->edge == RAISING)
        SET_BIT(TCCR1B, ICES1);
    else
        CLEAR_BIT(TCCR1B, ICES1);

    /* Initialize counters */
    TCNT1 = 0;
    ICR1 = 0;

    /* Enable ICU interrupt */
    TIMSK |= (1 << TICIE1);
}

void ICU_setCallBack(void (*a_ptr)(void))
{
    g_callBackPtr = a_ptr;
}

void ICU_setEdgeDetectionType(const ICU_EdgeType edgeType)
{
    if (edgeType == RAISING)
        SET_BIT(TCCR1B, ICES1);
    else
        CLEAR_BIT(TCCR1B, ICES1);
}

uint16 ICU_getInputCaptureValue(void)
{
    return ICR1;
}

void ICU_clearTimerValue(void)
{
    TCNT1 = 0;
}

void ICU_deInit(void)
{
    /* Stop Timer1 */
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    ICR1 = 0;

    /* Disable ICU interrupt */
    TIMSK &= ~(1 << TICIE1);

    g_callBackPtr = NULL_PTR;
}
