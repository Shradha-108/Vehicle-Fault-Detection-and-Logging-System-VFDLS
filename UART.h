#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <stdint.h>
#include"std_types.h"

typedef enum {DATA_5_BIT, DATA_6_BIT, DATA_7_BIT, DATA_8_BIT} UART_DataBits;
typedef enum {NO_PARITY, EVEN_PARITY, ODD_PARITY} UART_Parity;
typedef enum {ONE_STOP_BIT, TWO_STOP_BITS} UART_StopBits;

typedef struct {
    uint32 baudRate;
    UART_DataBits dataBits;
    UART_Parity parity;
    UART_StopBits stopBits;
} USART_ConfigType;

void UART_init(const USART_ConfigType *Config_Ptr);
void UART_sendByte(uint8_t data);
uint8_t UART_receiveByte(void);
void UART_sendString(const char *str);
void UART_receiveString(char *str, char terminator);
uint8_t UART_receiveByte_timeout(uint8_t *data, uint16_t timeout_ms);

#endif
