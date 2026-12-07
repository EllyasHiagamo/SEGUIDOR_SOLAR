#include <stdbool.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdlib.h>

#include "PWM.h"

#define bit(n) (1 << n)

void PWM_init(void)
{
    TCCR0A = 0X00;
    TCCR0B = 0x00;

    // Modo não-invertido no canal B (OC1B = PB2, pino 10) e fast PWM (WGM10 high)
    // TCCR1A = bit(COM1B1) | bit(WGM10) | bit(COM1A1) | bit(WGM11) | bit(COM1B0);

    TCCR0A = 0b10110011;
    TCCR0B = 0b00000011;

    // fast pwm (WGM12 high) e definição de preescaler como 64
    // CS11 high e CS10 high
    // TCCR1B = bit(WGM12) | bit(CS11) | bit(CS10) | bit(WGM13);
}

void motor_vel(uint8_t vel, volatile uint8_t *reg_ocr)
{
    // define um duty cicle especifico para uma porta OCR;
    *(reg_ocr) = vel;
}