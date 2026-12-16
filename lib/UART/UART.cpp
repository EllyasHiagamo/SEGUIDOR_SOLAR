// UART.cpp
#include "UART.h"
#include <avr/io.h>

void UART_init(void)
{
    // 9600 bps @ 16 MHz (Modo normal: UBRR0 = (16000000 / (16 * 9600)) - 1 = 103)
    UCSR0A = 0;
    UBRR0H = 0;
    UBRR0L = 103;

    // Habilita Transmissor (TXEN0) e Receptor (RXEN0 - já pronto para o futuro)
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);

    // Frame: 8 bits de dados, 1 stop bit, sem paridade (8N1)
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void UART_send_char(char c)
{
    while (!(UCSR0A & (1 << UDRE0)))
        ; // Aguarda buffer de transmissão esvaziar
    UDR0 = (uint8_t)c;
}

void UART_send_str(const char *str)
{
    while (*str)
    {
        UART_send_char(*str++);
    }
}

void UART_send_int16(int16_t val)
{
    if (val < 0)
    {
        UART_send_char('-');
        val = -val;
    }
    char buf[6];
    uint8_t i = 0;
    if (val == 0)
    {
        UART_send_char('0');
        return;
    }
    while (val > 0)
    {
        buf[i++] = (char)('0' + (val % 10));
        val /= 10;
    }
    while (i > 0)
    {
        UART_send_char(buf[--i]);
    }
}

void UART_send_float2(float val)
{
    if (val < 0.0f)
    {
        UART_send_char('-');
        val = -val;
    }
    uint16_t cent = (uint16_t)(val * 100.0f + 0.5f);
    UART_send_int16((int16_t)(cent / 100U));
    UART_send_char('.');
    uint8_t dec = (uint8_t)(cent % 100U);
    UART_send_char((char)('0' + (dec / 10U)));
    UART_send_char((char)('0' + (dec % 10U)));
}
