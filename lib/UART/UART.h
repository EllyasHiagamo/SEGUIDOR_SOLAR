// UART.h
#ifndef UART_H
#define UART_H

#include <stdint.h>

void UART_init(void);
void UART_send_char(char c);
void UART_send_str(const char *str);
void UART_send_int16(int16_t val);
void UART_send_float2(float val);

#endif
