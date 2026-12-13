#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include <stdbool.h>
#include <avr/io.h>

#define Encoder_ChA PD4 // Digital 4 (PCINT20)
#define Encoder_ChB PD2 // Digital 2 (PCINT18)
#define Encoder_SW  PD7 // Digital 7 (Botão SW do KY-040)

/**
 * @brief Configura PD2, PD4 e PD7 com pull-up interno e interrupção PCINT2
 */
void Encoder_init(void);

/**
 * @brief Retorna a posição em passos completos (encoderValue / 4)
 */
int32_t Encoder_get_position(void);

/**
 * @brief Detecta clique no botão SW com debounce de 250 ms
 */
bool Encoder_button_clicked(uint32_t now_ms);

#endif