#ifndef PWM_H
#define PWM_H

#include <stdint.h>

/***
 * @brief inicializa o PWM com as configurações: modo não invertido, Fast PWM (0-255) e preescaler = 64
 */
void PWM_init(void);

/***
 * @brief define a velociade (duty cycle) de um motor de acordo com a porta PWM no qual o enable do motor está conectado
 * @param vel a velocidade do motor (0-255)
 * @param reg_ocr ponteiro para a porta do motor (OCR..)
 */
void motor_vel(uint8_t vel, volatile uint16_t *reg_ocr);

#endif