#include <avr/io.h>
#include <util/delay.h>
#include <ADC.h>
#include <PWM.h>
#include <PID.h>
#include <Arduino.h>

// Constantes PID
#define KP 0.7f
#define KI 0.05f
#define KD 0.2f

// Limites da saída do PID
#define PID_MAX 127.0f
#define PID_MIN -127.0f
#define PWM_NEUTRAL 128
#define TRESHOLD 3 // não sei se ta servindo pra alguma coisa mesmo

// Tick do Timer1 = 64 / 16.000.000 Hz = 4 microssegundos
#define TICK_SEC 0.000004f

void timer1_init()
{
    TCCR1A = 0;
    TCCR1B = (1 << CS11) | (1 << CS10); // Modo Normal, prescaler = 64
    TCNT1 = 0;
}

int16_t compute_pid(int16_t error, float dt)
{
    static float integral = 0.0f;
    static int16_t prev_error = 0;

    // Proporcional
    float P = KP * (float)error;

    // Integral com proteção anti-windup
    float I = 0.0f;
    if (KI > 0.0f)
    {
        integral += (float)error * dt;
        float max_int = PID_MAX / KI;
        float min_int = PID_MIN / KI;
        if (integral > max_int)
            integral = max_int;
        else if (integral < min_int)
            integral = min_int;
        I = KI * integral;
    }

    // Derivativo
    float derivative = (float)(error - prev_error) / dt;
    float D = KD * derivative;
    prev_error = error;

    // Soma e limita entre -127 e +127
    float output = P + I + D;
    if (output > PID_MAX)
        output = PID_MAX;
    else if (output < PID_MIN)
        output = PID_MIN;

    return (int16_t)output;
}

int main()
{
    DDRD |= bit(PD6) | bit(PD5);
    DDRC = 0x00;
    PORTD = 0x00;

    PWM_init();
    ADC_init();
    timer1_init();

    // Garante que o motor comece parado
    motor_vel(PWM_NEUTRAL, &OCR0A);
    motor_vel(PWM_NEUTRAL, &OCR0B);

    Serial.begin(9600);

    uint8_t ldr_top = 0;
    uint8_t ldr_bottom = 0;
    uint8_t ldr_side = 0;
    int16_t error_vertical = 0;
    uint16_t last_ticks = TCNT1;
    uint16_t print_counter = 0;
    int16_t pid_out = 0;

    while (1)
    {
        // Leitura dos sensores
        ldr_top = ADC_read(PC0);
        ldr_bottom = ADC_read(PC1);

        error_vertical = (int16_t)ldr_top - (int16_t)ldr_bottom;

        // Contagem de tempo (dt)
        uint16_t current_ticks = TCNT1;
        uint16_t delta_ticks = current_ticks - last_ticks;
        last_ticks = current_ticks;
        float dt = (float)delta_ticks * TICK_SEC;

        pid_out = 0;

        if (dt > 0.0f && (error_vertical > TRESHOLD || error_vertical < -TRESHOLD))
        {
            pid_out = compute_pid(error_vertical, dt);
        }

        // Faz o desolcamento para que o pwm fique entre 0 e 255
        uint8_t pwm_val = (uint8_t)(PWM_NEUTRAL + pid_out);
        motor_vel(pwm_val, &OCR0A);
        motor_vel(pwm_val, &OCR0B);

        if (++print_counter >= 200)
        {
            print_counter = 0;
            Serial.print("Err: ");
            Serial.print(error_vertical);
            Serial.print(" | PWM: ");
            Serial.println(pwm_val);
        }
    }
}
