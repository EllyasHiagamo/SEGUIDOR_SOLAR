#include "I2C.h"
#include <avr/io.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define SCL_CLOCK 100000UL
#define TWI_TIMEOUT 10000U

static bool I2C_wait_twint(void)
{
    uint16_t timeout = TWI_TIMEOUT;
    while (!(TWCR & (1 << TWINT)))
    {
        if (--timeout == 0)
        {
            return false;
        }
    }
    return true;
}

void I2C_init(void)
{
    // Prescaler = 1 (TWPS1 = 0, TWPS0 = 0)
    TWSR = 0x00;
    // SCL = F_CPU / (16 + 2 * TWBR * 1) -> TWBR = 72 para 100 kHz em 16 MHz
    TWBR = (uint8_t)(((F_CPU / SCL_CLOCK) - 16UL) / 2UL);
    // Habilita o módulo TWI
    TWCR = (1 << TWEN);
}

void I2C_write_pcf8574(uint8_t addr, uint8_t data, bool backlight)
{
    uint8_t payload = backlight ? (data | LCD_BACKLIGHT) : (data & ~LCD_BACKLIGHT);

    // 1. Condição de START
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    if (!I2C_wait_twint())
        return;

    // 2. Envia endereço do escravo + bit de escrita (0)
    TWDR = (uint8_t)(addr << 1);
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!I2C_wait_twint())
        return;

    // 3. Envia o byte de dados ao PCF8574T
    TWDR = payload;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!I2C_wait_twint())
        return;

    // 4. Condição de STOP
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}