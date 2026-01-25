#include "Timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/*================== STATIC CALLBACK POINTERS ==================*/
static void (*g_timer0Callback)(void) = NULL_PTR;
static void (*g_timer1Callback)(void) = NULL_PTR;
static void (*g_timer2Callback)(void) = NULL_PTR;

/*================== TIMER INIT ==================*/
void TIMER_init(const Timer_ConfigType *Config_Ptr)
{
    switch (Config_Ptr->id)
    {
        /*---------------- TIMER0 ----------------*/
        case TIMER0_ID:
            TCNT0 = (uint8)Config_Ptr->initial_value;

            if (Config_Ptr->mode == TIMER_MODE_NORMAL)
            {
                TCCR0 = (1 << FOC0);        // Normal mode
                TIMSK |= (1 << TOIE0);      // Enable overflow interrupt
            }
            else if (Config_Ptr->mode == TIMER_MODE_CTC)
            {
                TCCR0 = (1 << WGM01) | (1 << FOC0);  // CTC mode
                OCR0 = (uint8)Config_Ptr->compare_value;
                TIMSK |= (1 << OCIE0);               // Enable compare match interrupt
            }

            /* Prescaler */
            TCCR0 &= 0xF8;
            TCCR0 |= (Config_Ptr->prescaler & 0x07);
            break;

        /*---------------- TIMER1 ----------------*/
        case TIMER1_ID:
            TCNT1 = Config_Ptr->initial_value;

            if (Config_Ptr->mode == TIMER_MODE_NORMAL)
            {
                TCCR1A = (1 << FOC1A) | (1 << FOC1B);
                TCCR1B = 0x00;              // Normal mode
                TIMSK |= (1 << TOIE1);
            }
            else if (Config_Ptr->mode == TIMER_MODE_CTC)
            {
                TCCR1A = (1 << FOC1A) | (1 << FOC1B);
                TCCR1B = (1 << WGM12);      // CTC mode
                OCR1A = Config_Ptr->compare_value;
                TIMSK |= (1 << OCIE1A);
            }

            /* Prescaler */
            TCCR1B &= 0xF8;
            TCCR1B |= (Config_Ptr->prescaler & 0x07);
            break;

        /*---------------- TIMER2 ----------------*/
        case TIMER2_ID:
            TCNT2 = (uint8)Config_Ptr->initial_value;

            if (Config_Ptr->mode == TIMER_MODE_NORMAL)
            {
                TCCR2 = (1 << FOC2);
                TIMSK |= (1 << TOIE2);
            }
            else if (Config_Ptr->mode == TIMER_MODE_CTC)
            {
                TCCR2 = (1 << WGM21) | (1 << FOC2);
                OCR2 = (uint8)Config_Ptr->compare_value;
                TIMSK |= (1 << OCIE2);
            }

            /* Prescaler */
            TCCR2 &= 0xF8;
            TCCR2 |= (Config_Ptr->prescaler & 0x07);
            break;
    }

    /* NOTE: Global interrupts (sei) is removed from here to be handled by the application */
}

/*================== CALLBACK SET ==================*/
void TIMER_setCallback(void (*a_ptr)(void), Timer_ID id)
{
    switch (id)
    {
        case TIMER0_ID: g_timer0Callback = a_ptr; break;
        case TIMER1_ID: g_timer1Callback = a_ptr; break;
        case TIMER2_ID: g_timer2Callback = a_ptr; break;
    }
}

/*================== TIMER STOP ==================*/
void TIMER_stop(Timer_ID id)
{
    switch (id)
    {
        case TIMER0_ID: TCCR0 &= 0xF8; break;
        case TIMER1_ID: TCCR1B &= 0xF8; break;
        case TIMER2_ID: TCCR2 &= 0xF8; break;
    }
}

/*================== TIMER DEINIT ==================*/
void TIMER_deInit(Timer_ID id)
{
    switch (id)
    {
        case TIMER0_ID:
            TCCR0 = 0;
            TIMSK &= ~((1 << TOIE0) | (1 << OCIE0));
            break;

        case TIMER1_ID:
            TCCR1A = 0;
            TCCR1B = 0;
            TIMSK &= ~((1 << TOIE1) | (1 << OCIE1A));
            break;

        case TIMER2_ID:
            TCCR2 = 0;
            TIMSK &= ~((1 << TOIE2) | (1 << OCIE2));
            break;
    }
}

/*================== INTERRUPT SERVICE ROUTINES ==================*/

/* TIMER0 Normal Mode */
ISR(TIMER0_OVF_vect)
{
    if (g_timer0Callback != NULL_PTR)
        g_timer0Callback();
}

/* TIMER0 CTC Mode */
ISR(TIMER0_COMP_vect)
{
    if (g_timer0Callback != NULL_PTR)
        g_timer0Callback();
}

/* TIMER1 Normal Mode */
ISR(TIMER1_OVF_vect)
{
    if (g_timer1Callback != NULL_PTR)
        g_timer1Callback();
}

/* TIMER1 CTC Mode */
ISR(TIMER1_COMPA_vect)
{
    if (g_timer1Callback != NULL_PTR)
        g_timer1Callback();
}

/* TIMER2 Normal Mode */
ISR(TIMER2_OVF_vect)
{
    if (g_timer2Callback != NULL_PTR)
        g_timer2Callback();
}

/* TIMER2 CTC Mode */
ISR(TIMER2_COMP_vect)
{
    if (g_timer2Callback != NULL_PTR)
        g_timer2Callback();
}
