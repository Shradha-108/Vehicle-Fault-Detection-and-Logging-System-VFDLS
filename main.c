#ifndef F_CPU
#define F_CPU 8000000UL
#endif

#include "uart.h"
#include "adc.h"
#include "lm.h"
#include "ultra.h"
#include "motor.h"
#include "gpio.h"
#include "switch.h"
#include "EEPROM.h"
#include <avr/io.h>
#include <util/delay.h>
#include <string.h>
#include <stdint.h>

#define START_BYTE 0xAA
#define END_BYTE   'S'
#define FAULT_END_BYTE '#'
#define MOTOR_SPEED 100
#define DTC_P001 "P001:DistanceTooClose"
#define DTC_P002 "P002:EngineOverHeat"

#define TEMP_THRESHOLD 70
#define DIST_THRESHOLD 10
#define MOTOR1_RUN_TIME_MS 3000
#define MOTOR2_RUN_TIME_MS 2000
#define EEPROM_START_ADDR 0x0000

volatile uint8_t systemRunning = 0;
char faults_log[128];
uint8_t faults_log_index = 0;
uint8_t logged_p001 = 0;
uint8_t logged_p002 = 0;
uint8_t alert_sent = 0;
uint16_t eeprom_write_addr = EEPROM_START_ADDR;

void UART_sendByte_safe(uint8_t data){
    while(!(UCSRA & (1 << UDRE)));
    UART_sendByte(data);
    _delay_ms(5);
}

void EEPROM_log_fault(const char *fault){
    uint8_t i = 0;
    while(fault[i] != '\0'){
        EEPROM_writeByte(eeprom_write_addr++, fault[i]);
        _delay_ms(5);
        i++;
    }
    EEPROM_writeByte(eeprom_write_addr++, ' ');
    _delay_ms(5);
}

void log_fault(const char *s, uint8_t *logged_flag){
    if(!(*logged_flag)){
        uint8_t len = strlen(s);
        if(faults_log_index + len + 2 < sizeof(faults_log)){
            strcpy(&faults_log[faults_log_index], s);
            faults_log_index += len;
            faults_log[faults_log_index++] = ' ';
            faults_log[faults_log_index] = '\0';
        }
        EEPROM_log_fault(s);
        *logged_flag = 1;
    }
}

void sendAlert(void){
    if(!alert_sent){
        UART_sendByte_safe('A'); UART_sendByte_safe('L');
        UART_sendByte_safe('E'); UART_sendByte_safe('R');
        UART_sendByte_safe('T'); UART_sendByte_safe(FAULT_END_BYTE);
        alert_sent = 1;
        systemRunning = 0;
        DC_Motor_Rotate(MOTOR1, MOTOR_STOP, 0);
        DC_Motor_Rotate(MOTOR2, MOTOR_STOP, 0);
    }
}

void sendLiveValues(void){
    uint8_t temp = LM35_getTemperature();
    uint16_t distance = Ultrasonic_readDistance();
    uint8_t dist8 = (uint8_t)(distance & 0xFF);
    uint8_t winState = 0;
    if(DC_Motor_getState(MOTOR1) != MOTOR_STOP) winState |= (1<<0);
    if(DC_Motor_getState(MOTOR2) != MOTOR_STOP) winState |= (1<<1);

    UART_sendByte_safe(START_BYTE);
    UART_sendByte_safe(temp);
    UART_sendByte_safe(dist8);
    UART_sendByte_safe(winState);
    UART_sendByte_safe(END_BYTE);
}

void sendFaultList(void){
    uint8_t data;
    uint16_t addr = EEPROM_START_ADDR;
    uint8_t empty = 1;

    while(1){
        EEPROM_readByte(addr++, &data);
        if(data == 0xFF || addr > 0x07FF) break;  // EEPROM empty or end
        UART_sendByte_safe(data);
        empty = 0;
    }

    if(empty){
        const char *s="No Faults";
        for(uint8_t i=0; s[i]!='\0'; i++) UART_sendByte_safe(s[i]);
    }

    UART_sendByte_safe(FAULT_END_BYTE);
}

void check_manual_switches(void){
    if(systemRunning) return;

    if(Switch_Read(MOTOR1_FORWARD_SWITCH_PORT_ID,MOTOR1_FORWARD_SWITCH_PIN_ID)==SWITCH_PRESSED)
        DC_Motor_Rotate(MOTOR1,MOTOR_CW,MOTOR_SPEED);
    else if(Switch_Read(MOTOR1_REVERSE_SWITCH_PORT_ID,MOTOR1_REVERSE_SWITCH_PIN_ID)==SWITCH_PRESSED)
        DC_Motor_Rotate(MOTOR1,MOTOR_ACW,MOTOR_SPEED);
    else DC_Motor_Rotate(MOTOR1,MOTOR_STOP,0);

    if(Switch_Read(MOTOR2_FORWARD_SWITCH_PORT_ID,MOTOR2_FORWARD_SWITCH_PIN_ID)==SWITCH_PRESSED)
        DC_Motor_Rotate(MOTOR2,MOTOR_CW,MOTOR_SPEED);
    else if(Switch_Read(MOTOR2_REVERSE_SWITCH_PORT_ID,MOTOR2_REVERSE_SWITCH_PIN_ID)==SWITCH_PRESSED)
        DC_Motor_Rotate(MOTOR2,MOTOR_ACW,MOTOR_SPEED);
    else DC_Motor_Rotate(MOTOR2,MOTOR_STOP,0);
}

void resetFaultsAndAlert(void){
    faults_log_index=0;
    logged_p001=0;
    logged_p002=0;
    alert_sent=0;
    faults_log[0]='\0';
    eeprom_write_addr = EEPROM_START_ADDR;

    // Erase EEPROM (optional)
    for(uint16_t i=0; i<512; i++){
        EEPROM_writeByte(i, 0xFF);
        _delay_ms(2);
    }
}

int main(void){
    USART_ConfigType uart_config={9600,DATA_8_BIT,NO_PARITY,ONE_STOP_BIT};
    UART_init(&uart_config);
    ADC_ConfigType adc_config={AVCC,F_CPU_64};
    ADC_init(&adc_config);
    Ultrasonic_init();
    LM35_init();
    DC_Motor_Init();
    EEPROM_init();

    Switch_Init(MOTOR1_FORWARD_SWITCH_PORT_ID,MOTOR1_FORWARD_SWITCH_PIN_ID);
    Switch_Init(MOTOR1_REVERSE_SWITCH_PORT_ID,MOTOR1_REVERSE_SWITCH_PIN_ID);
    Switch_Init(MOTOR2_FORWARD_SWITCH_PORT_ID,MOTOR2_FORWARD_SWITCH_PIN_ID);
    Switch_Init(MOTOR2_REVERSE_SWITCH_PORT_ID,MOTOR2_REVERSE_SWITCH_PIN_ID);

    UART_sendString("CTRL_READY#");

    uint32_t motor1_timer=0, motor2_timer=0;
    uint16_t live_counter=0;

    while(1){
        if(UCSRA & (1<<RXC)){
            uint8_t cmd=UART_receiveByte();
            switch(cmd){
                case '1': resetFaultsAndAlert(); systemRunning=1; UART_sendByte_safe('S'); break;
                case '2': sendLiveValues(); break;
                case '3': sendFaultList(); break;
                case '4': systemRunning=0; DC_Motor_Rotate(MOTOR1,MOTOR_STOP,0); DC_Motor_Rotate(MOTOR2,MOTOR_STOP,0); UART_sendByte_safe('T'); break;
                default: UART_sendByte_safe('X'); break;
            }
        }

        uint8_t current_temp=LM35_getTemperature();
        if(current_temp>90){
            log_fault(DTC_P002,&logged_p002);
            sendAlert();
        }

        if(!systemRunning) check_manual_switches();

        if(systemRunning){
            uint16_t dist=Ultrasonic_readDistance();

            if(current_temp>TEMP_THRESHOLD && motor1_timer==0){
                DC_Motor_Rotate(MOTOR1,MOTOR_CW,MOTOR_SPEED);
                motor1_timer=MOTOR1_RUN_TIME_MS;
            }

            if(dist<DIST_THRESHOLD && motor2_timer==0){
                DC_Motor_Rotate(MOTOR2,MOTOR_CW,MOTOR_SPEED);
                motor2_timer=MOTOR2_RUN_TIME_MS;
                log_fault(DTC_P001,&logged_p001);
            }

            if(motor1_timer>0){ if(motor1_timer>50) motor1_timer-=50; else { DC_Motor_Rotate(MOTOR1,MOTOR_STOP,0); motor1_timer=0; } }
            if(motor2_timer>0){ if(motor2_timer>50) motor2_timer-=50; else { DC_Motor_Rotate(MOTOR2,MOTOR_STOP,0); motor2_timer=0; } }

            live_counter+=50;
            if(live_counter>=500){ sendLiveValues(); live_counter=0; }

            _delay_ms(50);
        } else _delay_ms(50);
    }
}
