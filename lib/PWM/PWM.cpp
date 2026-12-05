#include <stdbool.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdlib.h>

#include "PWM.h"

#define bit(n) (1 << n)

void PWM_init(void)
{
    // Modo não-invertido no canal B (OC1B = PB2, pino 10) e fast PWM (WGM10 high)
    TCCR1A = bit(COM1B1) | bit(WGM10) | bit(COM0A1);

    // fast pwm (WGM12 high) e definição de preescaler como 64
    // CS11 high e CS10 high
    TCCR1B = bit(WGM12) | bit(CS11) | bit(CS10);
}

void motor_vel(uint8_t vel, volatile uint16_t *reg_ocr)
{
    // define um duty cicle especifico para uma porta OCR;
    *(reg_ocr) = vel;
}