#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <stdbool.h>

#define LCD_I2C_ADDR  0x27
#define LCD_BACKLIGHT 0x08 // Bit P3 do PCF8574T (luz de fundo ativa)

/**
 * @brief Inicializa o periférico TWI (I2C) em 100 kHz (F_CPU = 16 MHz)
 */
void I2C_init(void);

/**
 * @brief Envia 1 byte para o expansor PCF8574T via registradores TWI
 */
void I2C_write_pcf8574(uint8_t addr, uint8_t data, bool backlight);

#endif