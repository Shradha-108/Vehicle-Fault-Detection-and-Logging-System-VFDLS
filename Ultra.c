#include "Ultra.h"
#include "icu.h"
#include "gpio.h"
#include <util/delay.h>

static volatile uint16 timeHigh = 0;
static volatile uint8 edgeCount = 0;
static volatile uint8 captureDone = 0;


void Ultrasonic_init(void)
{
    ICU_ConfigType ICU_Config = {F_CPU_8, RAISING};
    ICU_init(&ICU_Config);
    ICU_setCallBack(Ultrasonic_edgeProcessing);
    //GPIO_setupPinDirection(ULTRASONIC_ECHO_PORT_ID, ULTRASONIC_ECHO_PIN_ID, PIN_INPUT);

    GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, PIN_OUTPUT);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_LOW);

}




void Ultrasonic_Trigger(void)
{
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_HIGH);
    _delay_us(10);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_LOW);
}




uint16 Ultrasonic_readDistance(void)
{
    Ultrasonic_Trigger();
uint16 distance ;



	distance = (uint16)(((uint32) (timeHigh * Sound_Speed )*Tick_Time))/2;

return distance ;

}




void Ultrasonic_edgeProcessing(void)
{
    edgeCount++;
    if(edgeCount == 1) {
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(FALLING);

    } else if(edgeCount == 2) {
        timeHigh = ICU_getInputCaptureValue();
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(RAISING);
        captureDone = 1;
        edgeCount = 0;

    }
}

