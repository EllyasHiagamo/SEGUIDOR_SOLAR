#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
//#include <Arduino.h>

#include <ADC.h>
#include <PWM.h>
#include <PID.h>
#include <I2C.h>
#include <LCD.h>
#include <ENC.h>
#include <UART.h>

#define bit(n) (1 << (n))

#define OFFSET_V 70
#define OFFSET_H 70

// Constantes PID iniciais
// #define KP 0.7f
// #define KI 0.05f
// #define KD 0.2f

#define KP 1.0f
#define KI 0.0f
#define KD 0.0f

// Passos de ajuste pelo encoder
#define PASSO_KP 0.05f
#define PASSO_KI 0.01f
#define PASSO_KD 0.05f

// Limites da saída do PID
#define PID_MAX 127.0f
#define PID_MIN -127.0f
#define PWM_NEUTRAL 128
#define TRESHOLD 3 // não sei se ta servindo pra alguma coisa mesmo

// Tick do Timer1 = 64 / 16.000.000 Hz = 4 microssegundos
#define TICK_SEC 0.000004f
#define TICKS_PER_MS 250U // 250 * 4 us = 1 ms

enum ParametroPID
{
    PARAM_KP = 0,
    PARAM_KI = 1,
    PARAM_KD = 2
};

float clamp_gain(float val, float min_val, float max_val)
{
    if (val < min_val)
        return min_val;
    if (val > max_val)
        return max_val;
    return val;
}

void atualizar_lcd_pid(float kp, float ki, float kd,
                       uint8_t param_sel, bool em_edicao,
                       int16_t err_v, int16_t err_h, bool mostrar_horizontal)
{
    char marcador = em_edicao ? '*' : '>';

    // Linha 0 (16 colunas exatas): ">Kp:0.70 Ki:0.05"
    LCD_SetCursor(0, 0);
    LCD_PrintChar((param_sel == PARAM_KP) ? marcador : ' ');
    LCD_Print("Kp:");
    LCD_PrintFloat2(kp);

    LCD_PrintChar((param_sel == PARAM_KI) ? marcador : ' ');
    LCD_Print("Ki:");
    LCD_PrintFloat2(ki);

    // Linha 1 (16 colunas exatas): " Kd:0.20 Ev:+000"
    LCD_SetCursor(0, 1);
    LCD_PrintChar((param_sel == PARAM_KD) ? marcador : ' ');
    LCD_Print("Kd:");
    LCD_PrintFloat2(kd);

    LCD_PrintChar(' ');
    if (mostrar_horizontal)
    {
        LCD_Print("Eh:");
        LCD_PrintSigned3(err_h);
    }
    else
    {
        LCD_Print("Ev:");
        LCD_PrintSigned3(err_v);
    }
}

void timer1_init()
{
    TCCR1A = 0;
    TCCR1B = (1 << CS11) | (1 << CS10); // Modo Normal, prescaler = 64
    TCNT1 = 0;
}

void set_PWM(uint8_t pwm_val, volatile uint8_t *pwm_reg, volatile uint8_t *pwm_reg_inv)
{
    motor_vel(pwm_val, pwm_reg);
    motor_vel(pwm_val, pwm_reg_inv);
}

/* NÃO USAMOS MAIS Arduino.h
void serial_print(int16_t error_vertical, uint8_t pwm_val_vertical, int16_t error_horizontal, uint8_t pwm_val_horizontal)
{
    // Serial.print("Err_vertical: ");
    // Serial.print(error_vertical);
    // Serial.print(" | PWM_vertical: ");
    // Serial.println(pwm_val_vertical);
    Serial.print("Err_horizontal: ");
    Serial.print(error_horizontal);
    Serial.print(" | PWM_horizontal: ");
    Serial.println(pwm_val_horizontal);
}
*/

void enviar_telemetria_uart(int16_t ev, int16_t eh, uint8_t top, uint8_t bot, uint8_t side)
{
    UART_send_str("T:");
    UART_send_int16(ev);
    UART_send_char(',');
    UART_send_int16(eh);
    UART_send_char(',');
    UART_send_int16(top);
    UART_send_char(',');
    UART_send_int16(bot);
    UART_send_char(',');
    UART_send_int16(side);
    UART_send_char('\n');
}

void enviar_pid_uart(float kp, float ki, float kd)
{
    UART_send_str("P:");
    UART_send_float2(kp);
    UART_send_char(',');
    UART_send_float2(ki);
    UART_send_char(',');
    UART_send_float2(kd);
    UART_send_char('\n');
}

int main()
{
    // Saídas PWM: PD6 (OC0A), PD5 (OC0B), PD3 (OC2B) e PB3 (OC2A)
    DDRD |= bit(PD6) | bit(PD5) | bit(PD3);
    DDRB |= bit(PB3);
    DDRC = 0x00;
    PORTD = 0x00;

    DDRB &= ~bit(PB0);   // entrada
    PORTB |= bit(PB0);   // pull-up interno (chave ligada ao GND)

    PWM_init();
    ADC_init();
    timer1_init();
    Encoder_init();

    // Garante que o motor comece parado
    motor_vel(PWM_NEUTRAL, &OCR0A);
    motor_vel(PWM_NEUTRAL, &OCR0B);
    motor_vel(PWM_NEUTRAL, &OCR2A);
    motor_vel(PWM_NEUTRAL, &OCR2B);

    //Serial.begin(9600); //SUBSTITUIDO POR UART
    UART_init();

    uint8_t ldr_top = 0;
    uint8_t ldr_bottom = 0;
    uint8_t ldr_side = 0;
    int16_t error_vertical = 0;
    int16_t error_horizontal = 0;
    uint16_t last_ticks = TCNT1;
    int16_t pid_out_vertical = 0;
    int16_t pid_out_horizontal = 0;

    PID pid_Vertical(KP, KI, KD, PID_MIN, PID_MAX);
    PID pid_Horizontal(KP, KI, KD, PID_MIN, PID_MAX);

    sei(); // Habilitando interrupções globais pro encoder (PCINT2)
    I2C_init();
    LCD_Config();

    float kp = KP;
    float ki = KI;
    float kd = KD;

    uint8_t paramSelecionado = PARAM_KP;
    bool modoEdicao = false;
    bool mostrarErroHorizontal = false;
    int32_t ultimaPosEncoder = Encoder_get_position();

    uint16_t sub_ms_ticks = 0;
    uint32_t system_ms = 0;
    uint32_t ultimo_refresh_lcd_ms = 0;
    uint32_t ultimo_toggle_erro_ms = 0;
    uint32_t ultimo_envio_uart_ms = 0;

    atualizar_lcd_pid(kp, ki, kd, paramSelecionado, modoEdicao, 0, 0, false);
    enviar_pid_uart(kp, ki, kd);

    while (1)
    {
        // Leitura dos sensores e cálculo dos erros atuais
        ldr_top = ADC_read(PC0);
        ldr_bottom = ADC_read(PC1);
        ldr_side = ADC_read(PC2);

        int16_t horizontal_inverso = (PINB & bit(PB0)) ? 1 : -1;
        error_vertical = (int16_t)ldr_top - (int16_t)ldr_bottom - OFFSET_V;
        error_horizontal = ((int16_t)((ldr_top / 2) + (ldr_bottom / 2)) - (int16_t)ldr_side);
        error_horizontal *= horizontal_inverso;

        // Contagem de tempo (dt)
        uint16_t current_ticks = TCNT1;
        uint16_t delta_ticks = current_ticks - last_ticks;
        last_ticks = current_ticks;
        float dt = (float)delta_ticks * TICK_SEC;

        // Contagem de tempo (relógio em ms para o LCD)
        sub_ms_ticks += delta_ticks;
        while (sub_ms_ticks >= TICKS_PER_MS)
        {
            sub_ms_ticks -= TICKS_PER_MS;
            system_ms++;
        }

        // Processamento do encoder e ajuste em tempo real dos parâmetros PID
        bool precisaAtualizarLCD = false;

        if (Encoder_button_clicked(system_ms))
        {
            modoEdicao = !modoEdicao;
            precisaAtualizarLCD = true;
        }

        int32_t posAtual = Encoder_get_position();
        int32_t deltaEncoder = posAtual - ultimaPosEncoder;

        if (deltaEncoder != 0)
        {
            ultimaPosEncoder = posAtual;

            if (!modoEdicao)
            {
                // Navega entre Kp (0), Ki (1) e Kd (2)
                int32_t novoIndice = ((int32_t)paramSelecionado + deltaEncoder) % 3;
                if (novoIndice < 0)
                    novoIndice += 3;
                paramSelecionado = (uint8_t)novoIndice;
            }
            else
            {
                // Ajusta a constante selecionada e atualiza os dois PIDs imediatamente
                if (paramSelecionado == PARAM_KP)
                {
                    kp = clamp_gain(kp + (float)deltaEncoder * PASSO_KP, 0.00f, 9.95f);
                }
                else if (paramSelecionado == PARAM_KI)
                {
                    ki = clamp_gain(ki + (float)deltaEncoder * PASSO_KI, 0.00f, 9.99f);
                }
                else if (paramSelecionado == PARAM_KD)
                {
                    kd = clamp_gain(kd + (float)deltaEncoder * PASSO_KD, 0.00f, 9.95f);
                }

                pid_Vertical.setGains(kp, ki, kd);
                pid_Horizontal.setGains(kp, ki, kd);
                enviar_pid_uart(kp, ki, kd);
            }

            precisaAtualizarLCD = true;
        }

        pid_out_vertical = 0;
        pid_out_horizontal = 0;

        if (dt > 0.0f)
        {
            if ((error_vertical > TRESHOLD || error_vertical < -TRESHOLD))
                pid_out_vertical = pid_Vertical.compute(error_vertical, dt);

            if ((error_horizontal > TRESHOLD || error_horizontal < -TRESHOLD))
                pid_out_horizontal = pid_Horizontal.compute(error_horizontal, dt);
        }

        // Faz o desolcamento para que o pwm fique entre 0 e 255
        uint8_t pwm_val_vertical = (uint8_t)(PWM_NEUTRAL + pid_out_vertical);
        set_PWM(pwm_val_vertical, &OCR0A, &OCR0B);
        uint8_t pwm_val_horizontal = (uint8_t)(PWM_NEUTRAL + pid_out_horizontal);
        set_PWM(pwm_val_horizontal, &OCR2A, &OCR2B);

        if (system_ms - ultimo_envio_uart_ms >= 1000U)
        {
            ultimo_envio_uart_ms = system_ms;
            enviar_telemetria_uart(error_vertical, error_horizontal, ldr_top, ldr_bottom, ldr_side);
        }

        // Atualização periódica do erro no display LCD (sem bloquear o PID)
        if (system_ms - ultimo_toggle_erro_ms >= 1500U)
        {
            ultimo_toggle_erro_ms = system_ms;
            mostrarErroHorizontal = !mostrarErroHorizontal;
            precisaAtualizarLCD = true;
        }

        if (precisaAtualizarLCD || (system_ms - ultimo_refresh_lcd_ms >= 250U))
        {
            ultimo_refresh_lcd_ms = system_ms;
            atualizar_lcd_pid(kp, ki, kd,
                              paramSelecionado, modoEdicao,
                              error_vertical, error_horizontal, mostrarErroHorizontal);
        }
    }
}
