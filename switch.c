#include "switch.h"
#include "gpio.h"

/* مفترض أن GPIO_writePin(PORT, PIN, LOGIC_HIGH) يفعل الـ pull-up لو كان المدخل */
void Switch_Init(uint8_t port_id, uint8_t pin_id)
{
    GPIO_setupPinDirection(port_id, pin_id, PIN_INPUT);
    GPIO_writePin(port_id, pin_id, LOGIC_HIGH); /* enable pull-up */
}

SwitchState Switch_Read(uint8_t port_id, uint8_t pin_id)
{
    uint8_t val = GPIO_readPin(port_id, pin_id);
    /* افتراض: السويتشات موصولة إلى GND عند الضغط (active low) */
    if (val == LOGIC_LOW) return SWITCH_PRESSED;
    else return SWITCH_NOT_PRESSED;
}
