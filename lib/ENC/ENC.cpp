#include "ENC.h"
#include <avr/interrupt.h>
#include <Arduino.h>

static volatile uint8_t lastEncoded = 0;
static volatile int32_t encoderValue = 0;
static uint32_t lastButtonPressMs = 0;

void Encoder_init(void)
{
    // Define PD2, PD4 e PD7 como entradas
    DDRD &= ~((1 << Encoder_ChA) | (1 << Encoder_ChB) | (1 << Encoder_SW));
    // Ativa pull-ups internos
    PORTD |= (1 << Encoder_ChA) | (1 << Encoder_ChB) | (1 << Encoder_SW);

    uint8_t MSB = (PIND & (1 << Encoder_ChA)) ? 1 : 0;
    uint8_t LSB = (PIND & (1 << Encoder_ChB)) ? 1 : 0;
    lastEncoded = (MSB << 1) | LSB;

    // Habilita Pin Change Interrupt no PORTD (PCIE2) para PD4 e PD2
    PCICR |= (1 << PCIE2);
    PCMSK2 |= (1 << PCINT20) | (1 << PCINT18);
}

int32_t Encoder_get_position(void)
{
    uint8_t sreg = SREG;
    cli();
    int32_t raw = encoderValue;
    SREG = sreg;

    return raw / 4;
}

bool Encoder_button_clicked(uint32_t now_ms)
{
    bool pressed = !(PIND & (1 << Encoder_SW));

    if (pressed && (now_ms - lastButtonPressMs >= 250U))
    {
        lastButtonPressMs = now_ms;
        return true;
    }
    return false;
}

ISR(PCINT2_vect)
{
    uint8_t MSB = (PIND & (1 << Encoder_ChA)) ? 1 : 0;
    uint8_t LSB = (PIND & (1 << Encoder_ChB)) ? 1 : 0;

    uint8_t encoded = (MSB << 1) | LSB;
    uint8_t sum = (lastEncoded << 2) | encoded;

    if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011)
    {
        encoderValue++;
    }
    else if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000)
    {
        encoderValue--;
    }
    lastEncoded = encoded;
    Serial.println(encoderValue);
}