#include <avr/io.h>
#include <util/delay.h>
#include <ADC.h>
#include <PWM.h>
#include <Arduino.h>

#define TRUE 1
int main()
{
    DDRD = 0xFF;
    DDRC = 0x00;

    // define PB2 como saida
    DDRD |= bit(PD6) | bit(PD5);

    PORTD = 0x00;

    PWM_init();
    ADC_init();

    Serial.begin(9600);

    while (TRUE)
    {
        uint8_t vel = ADC_read(PC0);
        motor_vel(vel, &OCR0A);
        motor_vel(vel, &OCR0B);
        Serial.println(vel);
    }
}
