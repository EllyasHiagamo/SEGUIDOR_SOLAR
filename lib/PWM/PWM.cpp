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
    TCCR0A = bit(COM0A1) | bit(COM0B1) | bit(COM0B0) | bit(WGM01) | bit(WGM00);
    // TCCR0B = 0b00000011;
    TCCR0B = bit(CS01) | bit(CS00);
}

void motor_vel(uint8_t vel, volatile uint8_t *reg_ocr)
{
    // define um duty cicle especifico para uma porta OCR;
    *(reg_ocr) = vel;
}