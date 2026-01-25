#include "uart.h"
#include <util/delay.h>

#ifndef F_CPU
#define F_CPU 8000000UL
#endif

void UART_init(const USART_ConfigType *Config_Ptr) {
    uint16 ubrr_value = (uint16)((F_CPU / (16UL * Config_Ptr->baudRate)) - 1);
    UBRRL = (uint8)ubrr_value;
    UBRRH = (uint8)(ubrr_value >> 8);

    UCSRB = (1 << RXEN) | (1 << TXEN);
    UCSRC = (1 << URSEL);

    switch (Config_Ptr->dataBits) {
        case DATA_5_BIT: UCSRC &= ~((1 << UCSZ1) | (1 << UCSZ0)); break;
        case DATA_6_BIT: UCSRC = (UCSRC & ~(1 << UCSZ1)) | (1 << UCSZ0); break;
        case DATA_7_BIT: UCSRC = (UCSRC | (1 << UCSZ1)) & ~(1 << UCSZ0); break;
        case DATA_8_BIT: UCSRC |= (1 << UCSZ1) | (1 << UCSZ0); break;
    }

    switch (Config_Ptr->parity) {
        case NO_PARITY: UCSRC &= ~((1 << UPM1) | (1 << UPM0)); break;
        case EVEN_PARITY: UCSRC = (UCSRC & ~(1 << UPM0)) | (1 << UPM1); break;
        case ODD_PARITY: UCSRC |= (1 << UPM1) | (1 << UPM0); break;
    }

    switch (Config_Ptr->stopBits) {
        case ONE_STOP_BIT: UCSRC &= ~(1 << USBS); break;
        case TWO_STOP_BITS: UCSRC |= (1 << USBS); break;
    }
}

void UART_sendByte(uint8_t data) {
    while (!(UCSRA & (1 << UDRE)));
    UDR = data;
    _delay_ms(10); // Delay لتقليل Frame Error عند 9600
}

uint8_t UART_receiveByte(void) {
    while (1) {
        while (!(UCSRA & (1 << RXC)));
        uint8_t status = UCSRA;
        uint8_t data = UDR;
        if (!(status & (1 << FE))) return data; // بدون خطأ
        volatile uint8_t tmp = data; (void)tmp; // تجاهل البايت المعطوب
    }
}

uint8_t UART_receiveByte_timeout(uint8_t *data, uint16_t timeout_ms) {
    uint16_t waited = 0;
    while (waited < timeout_ms) {
        if (UCSRA & (1 << RXC)) {
            uint8_t status = UCSRA;
            uint8_t tmp = UDR;
            if (!(status & (1 << FE))) {
                *data = tmp;
                return 1; // تم الاستقبال بنجاح
            }
        }
        _delay_ms(10);
        waited += 10;
    }
    return 0; // Timeout
}

void UART_sendString(const char *str) {
    while (*str) UART_sendByte((uint8_t)*str++);
}

void UART_receiveString(char *str, char terminator) {
    char c;
    while ((c = UART_receiveByte()) != terminator) *str++ = c;
    *str = '\0';
}
