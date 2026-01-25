#include "pwm.h"
#include <avr/io.h>

void PWM_init(const PWM_ConfigType *Config_Ptr)
{
    switch(Config_Ptr->timer_id)
    {
        case PWM_TIMER0:
            DDRB |= (1 << PB3); // OC0 as output
            TCCR0 = 0;
            // Fast PWM
            TCCR0 |= (1 << WGM00) | (1 << WGM01);

            // Mode selection
            if(Config_Ptr->mode == PWM_NON_INVERTING)
                TCCR0 |= (1 << COM01);
            else
                TCCR0 |= (1 << COM01) | (1 << COM00);

            // Prescaler
            TCCR0 = (TCCR0 & 0xF8) | (Config_Ptr->prescaler & 0x07);

            // Initial duty cycle
            PWM_setDutyCycle(PWM_TIMER0, Config_Ptr->duty_cycle);
            break;
        case PWM_TIMER1:
            DDRB |= (1<<PB1); // OC1A as output
            TCCR1A = 0;
            TCCR1B = 0;

            // Fast PWM 10-bit mode
            TCCR1A |= (1<<WGM10) | (1<<WGM11);
            TCCR1B |= (1<<WGM12);

            // Mode selection
            if(Config_Ptr->mode == PWM_NON_INVERTING)
                TCCR1A |= (1<<COM1A1);
            else
                TCCR1A |= (1<<COM1A1) | (1<<COM1A0);

            // Prescaler
            TCCR1B = (TCCR1B & 0xF8) | (Config_Ptr->prescaler & 0x07);

            // Initial duty cycle
            OCR1A = (uint16)((Config_Ptr->duty_cycle * 1023UL)/100UL);
            break;


        case PWM_TIMER2:
            DDRD |= (1 << PD7); // OC2 as output
            TCCR2 = 0;
            TCCR2 |= (1 << WGM20) | (1 << WGM21);

            if(Config_Ptr->mode == PWM_NON_INVERTING)
                TCCR2 |= (1 << COM21);
            else
                TCCR2 |= (1 << COM21) | (1 << COM20);

            TCCR2 = (TCCR2 & 0xF8) | (Config_Ptr->prescaler & 0x07);
            PWM_setDutyCycle(PWM_TIMER2, Config_Ptr->duty_cycle);
            break;
    }
}

void PWM_setDutyCycle(PWM_TimerIdType timer_id, uint8 duty_cycle)
{
    if(duty_cycle > 100) duty_cycle = 100;
    uint8 compare_value = (uint8)((duty_cycle * 255UL) / 100UL);

    if(timer_id == PWM_TIMER0) OCR0 = compare_value;
    else if(timer_id == PWM_TIMER2) OCR2 = compare_value;
}

void PWM_stop(PWM_TimerIdType timer_id)
{
    if(timer_id == PWM_TIMER0) TCCR0 &= 0xF8;
    else if(timer_id == PWM_TIMER2) TCCR2 &= 0xF8;
}

void PWM_deinit(PWM_TimerIdType timer_id)
{
    if(timer_id == PWM_TIMER0)
    {
        TCCR0 = 0;
        OCR0 = 0;
        DDRB &= ~(1 << PB3);
    }
    else if(timer_id == PWM_TIMER2)
    {
        TCCR2 = 0;
        OCR2 = 0;
        DDRD &= ~(1 << PD7);
    }
}
