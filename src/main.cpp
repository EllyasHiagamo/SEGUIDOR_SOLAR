#include <avr/io.h>
#include <util/delay.h>
#include <Arduino.h> //remover depois
#include <ADC.h>
#include <PWM.h>

#define TRUE 1

/* porta PB2 - 10 (arduino) */
#define EN_MOTOR_1 2
/* porta PB3 - 11 (arduino) */
#define EN_MOTOR_2 3
/* porta PD2 - 2 (arduino) */
#define IN_1_M1 2
/* porta PD4 - 4 (arduino) */
#define IN_2_M1 4

#define bit(n) (1 << n)

int main()
{
    DDRB = 0x00;
    DDRD = 0x00;

    // define PB2 como saida
    DDRB |= bit(EN_MOTOR_1);
    // define PB3 como saida
    DDRB |= bit(EN_MOTOR_2);
    // define PD2 como saida
    DDRD |= bit(IN_1_M1);
    // define PD4 como saida
    DDRD |= bit(IN_2_M1);

    PORTD = 0x00;
    PORTB = 0x00;

    PWM_init();

    uint8_t motor_velocity = 128;

    while (TRUE)
    {
        // primeiro simulador do adc
        // define a direção do primeiro motor
        PORTD |= bit(2);
        PORTD &= ~bit(4);
        // analogWrite(PB2, motor_velocity);
        // _delay_ms(4000);
        // analogWrite(PB2, 0);
        // PORTD &= ~bit(2);
        // PORTD |= bit(4);
        // analogWrite(PB2, motor_velocity);
        // _delay_ms(4000);
        // analogWrite(PB2, 0);

        for (int i = 0; i <= 255; i++)
        {
            motor_vel(i, &OCR1B);
            _delay_ms(100);
        }
    }
}