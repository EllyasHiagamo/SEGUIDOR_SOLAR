#include <stdbool.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdlib.h>

#include "PWM.h"

#define bit(n) (1 << n)

void PWM_init(void)
{
    // TCCR0A = 0X00;
    // TCCR0B = 0x00;

    // TCCR0A = 0b10110011;
    // Waveform Generation Mode Bit Description : Fast PWM (WGM00=1 and (WGM01=1));
    // Fast PWM mode: (non-inverting mode).                (COM0A1 = 1)
    // Fast PWM mode: (inverting mode).                    (COM0B0 = 1; COM0B1 = 1).
    TCCR0A = bit(COM0A1) | bit(COM0B1) | bit(COM0B0) | bit(WGM01) | bit(WGM00);
    // TCCR0B = 0b00000011;

    // Clock Select Bit Description: clkI/O/64 (From prescaler) (CSO1 = 1 and CS00 = 1)
    TCCR0B = bit(CS01) | bit(CS00);

    // Waveform Generation Mode Bit Description: Fast PWM (WGM21 = 1 and WGM20 = 1)
    // Fast PWM Mode: (non-inverting mode 0C2A).          (COM2A1 = 1)
    // Fast PWM Mode: (inverting mode 0C2B).              (COM2B1 = 1 and COM2B0 = 1)
    TCCR2A = bit(WGM21) | bit(WGM20) | bit(COM2A1) | bit(COM2B1) | bit(COM2B0);
    // clkT2S/64 (From prescaler)
    TCCR2B = bit(CS22);
}

void motor_vel(uint8_t vel, volatile uint8_t *reg_ocr)
{
    // define um duty cicle especifico para uma porta OCR;
    *(reg_ocr) = vel;
}