#ifndef F_CPU
#define F_CPU 8000000UL
#endif

#include "lcd.h"
#include "gpio.h"
#include "uart.h"
#include "keypad.h"
#include "Timer.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <string.h>

#define START_BYTE 0xAA
#define END_BYTE 'S'
#define FAULT_END_BYTE '#'
#define KEY_DEBOUNCE 50
#define BYTE_TIMEOUT_MS 1000
#define TEN_SECONDS_CYCLES 20

USART_ConfigType uart_config={9600,DATA_8_BIT,NO_PARITY,ONE_STOP_BIT};

volatile uint8_t timerFlag=0,timerCounter=0,timerActive=0;
volatile uint8_t current_key_mode=0;
volatile uint8_t expect_values=0;
volatile uint8_t expect_faults=0;

void TimerCallback(void){ timerFlag=1; }
void startTimer(void){
    Timer_ConfigType timer1Config={TIMER1_ID,TIMER_MODE_CTC,TIMER_PRESCALER_1024,0,3906};
    TIMER_init(&timer1Config);
    TIMER_setCallback(TimerCallback,TIMER1_ID);
    timerCounter=0; timerActive=1;
}
void stopTimer(void){ TIMER_deInit(TIMER1_ID); timerActive=0; timerCounter=0; }

void displayMenu(void){
    LCD_clearScreen();
    LCD_displayString("1-Start 2-Values");
    LCD_moveCursor(1,0);
    LCD_displayString("3-Faults 4-Stop");
    current_key_mode=0;
}

void displayLive(uint8_t temp,uint8_t dist,uint8_t winState){
    static uint8_t last_temp=0xFF,last_dist=0xFFFF,last_win=0xFF;
    if(temp!=last_temp || dist!=last_dist || winState!=last_win){
        LCD_clearScreen();
        LCD_displayStringRowColumn(0,0,"Temp:"); LCD_intgerToString(temp); LCD_displayString("C");
        LCD_displayStringRowColumn(1,0,"Dist:"); LCD_intgerToString(dist); LCD_displayString("cm");
        LCD_displayStringRowColumn(2,0,"W1:"); LCD_displayString((winState&0x01)?"Open":"Close");
        LCD_displayStringRowColumn(2,10,"W2:"); LCD_displayString((winState&0x02)?"Open":"Close");
        LCD_displayStringRowColumn(3,0,"Monitoring Active...");
        last_temp=temp; last_dist=dist; last_win=winState;
    }
}

void displayAlert(void){
    stopTimer();
    LCD_clearScreen();
    LCD_displayString("!! OVERHEAT ALERT !!");
    LCD_moveCursor(1,0);
    LCD_displayString("Press any key...");
    while(KEYPAD_getPressedKey()==0xFF) _delay_ms(100);
    LCD_clearScreen();
    displayMenu();
}

int main(void){
    LCD_init();
    UART_init(&uart_config);
    KEYPAD_init();
    sei();

    LCD_clearScreen();
    LCD_displayString("VFDLS HMI Ready");
    _delay_ms(800);
    displayMenu();

    uint8_t lastKey=0xFF;

    while(1){
        if(timerFlag && timerActive){ timerFlag=0; timerCounter++; if(timerCounter>=TEN_SECONDS_CYCLES){ stopTimer(); displayMenu(); } }

        uint8_t key=KEYPAD_getPressedKey();
        if(key!=0xFF && key!=lastKey){
            _delay_ms(KEY_DEBOUNCE);
            key=KEYPAD_getPressedKey();
            switch(key){
                case '1': UART_sendByte('1'); LCD_clearScreen(); LCD_displayString("Operation Started!"); LCD_moveCursor(1,0); LCD_displayString("Monitoring Active..."); current_key_mode=3; startTimer(); break;
                case '2': expect_values=1; expect_faults=0; UART_sendByte('2'); LCD_clearScreen(); LCD_displayString("Waiting Data..."); current_key_mode=1; startTimer(); break;
                case '3': expect_faults=1; expect_values=0; UART_sendByte('3'); LCD_clearScreen(); LCD_displayString("Getting Faults..."); current_key_mode=2; startTimer(); break;
                case '4': UART_sendByte('4'); LCD_clearScreen(); LCD_displayString("System Monitoring"); LCD_moveCursor(1,0); LCD_displayString("Stopped! Returning..."); current_key_mode=3; stopTimer(); _delay_ms(1000); displayMenu(); break;
                default: break;
            }
            lastKey=key;
        }
        if(key==0xFF) lastKey=0xFF;

        if((UCSRA & (1<<RXC)) && current_key_mode!=1 && current_key_mode!=2){
            uint8_t c=UDR;
            if(c=='A'){
                char tmp[6]={'A',0,0,0,0,0}; uint8_t ok=1;
                for(uint8_t i=1;i<5;i++){ if(!UART_receiveByte_timeout((uint8_t*)&tmp[i],100)){ ok=0; break; } }
                if(ok && strncmp(tmp,"ALERT",5)==0){ uint8_t endb; UART_receiveByte_timeout(&endb,80); displayAlert(); continue; }
            }
        }

        if(expect_values){
            uint8_t b;
            if(UART_receiveByte_timeout(&b,BYTE_TIMEOUT_MS)){
                if(b==START_BYTE){
                    uint8_t temp,dist,win,end;
                    if(!UART_receiveByte_timeout(&temp,BYTE_TIMEOUT_MS)) goto reset_value_expect;
                    if(!UART_receiveByte_timeout(&dist,BYTE_TIMEOUT_MS)) goto reset_value_expect;
                    if(!UART_receiveByte_timeout(&win,BYTE_TIMEOUT_MS)) goto reset_value_expect;
                    if(!UART_receiveByte_timeout(&end,BYTE_TIMEOUT_MS)) goto reset_value_expect;
                    if(end==END_BYTE) displayLive(temp,dist,win);
                    expect_values=0;
                }
            } else { reset_value_expect:; expect_values=0; stopTimer(); LCD_clearScreen(); LCD_displayString("No Data Received"); _delay_ms(700); displayMenu(); }
        }

        if(expect_faults){
            char buf[128]; uint8_t idx=0; uint8_t ch; uint16_t waited=0;
            while(waited<4000){
                if(UART_receiveByte_timeout(&ch,100)){
                    if(ch==FAULT_END_BYTE) break;
                    if(idx<sizeof(buf)-1) buf[idx++]=(char)ch;
                    waited=0;
                } else waited+=100;
            }
            if(ch==FAULT_END_BYTE){
                buf[idx]='\0'; expect_faults=0; stopTimer(); LCD_clearScreen(); LCD_displayString("Faults:");
                if(idx==0) LCD_displayStringRowColumn(1,0,"No Faults");
                else { if(strlen(buf)>16){ char line1[17]; strncpy(line1,buf,16); line1[16]='\0'; LCD_displayStringRowColumn(1,0,line1); LCD_displayStringRowColumn(2,0,&buf[16]); } else LCD_displayStringRowColumn(1,0,buf); }
                current_key_mode=2; startTimer();
            } else { expect_faults=0; stopTimer(); LCD_clearScreen(); LCD_displayString("Fault Read Timeout"); _delay_ms(700); displayMenu(); }
        }

        if((UCSRA & (1<<RXC)) && !expect_values && !expect_faults){ volatile uint8_t d=UDR; (void)d; }
    }
    return 0;
}
