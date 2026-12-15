#include "LCD.h"
#include "I2C.h"
#include <util/delay.h>
#include <Arduino.h>

#define bit(n) (1 << (n))

static void LCD_PulseEnable(uint8_t data)
{
    I2C_write_pcf8574(LCD_I2C_ADDR, data | bit(2), true);  // E = 1 (P2)
    _delay_us(1);
    I2C_write_pcf8574(LCD_I2C_ADDR, data & ~bit(2), true); // E = 0
    _delay_us(50);
}

static void LCD_WriteNibble(uint8_t nibble, uint8_t D_I)
{
    uint8_t rs = (D_I == RS_D) ? bit(0) : 0; // RS = P0
    uint8_t pacote = (nibble & 0xF0) | rs;
    LCD_PulseEnable(pacote);
}

void LCD_Config(void)
{
    LCD_Config4();
}

void LCD_Config4(void)
{
    _delay_ms(50);

    for (uint8_t i = 0; i <= 2; i++)
    {
        LCD_WriteNibble(LCD_Init & 0xF0, RS_I);
        _delay_ms(5);
    }
    LCD_WriteNibble(0x20, RS_I);
    _delay_ms(1);

    LCD_Write(FunctionSet_4, RS_I);
    LCD_Write(DisplayCtr_OFF, RS_I);
    LCD_Write(ClearDisplay, RS_I);
    LCD_Write(EntryModeSet_Inc, RS_I);
    LCD_Write(DisplayCtr_ON, RS_I);
}

void LCD_Write(uint8_t Data, uint8_t D_I)
{
    LCD_WriteNibble(Data & 0xF0, D_I);        // Nibble mais significativo
    LCD_WriteNibble((Data << 4) & 0xF0, D_I); // Nibble menos significativo

    if (D_I == RS_I && (Data == ClearDisplay || Data == ReturnHome))
    {
        _delay_ms(2);
    }
}

void LCD_SetCursor(uint8_t col, uint8_t row)
{
    uint8_t endereco = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_Write(endereco, RS_I);
}

void LCD_Print(const char *texto)
{
    for (uint16_t i = 0; texto[i] != '\0'; i++)
    {
        LCD_Write((uint8_t)texto[i], RS_D);
    }
}

void LCD_PrintChar(char c)
{
    LCD_Write((uint8_t)c, RS_D);
}

void LCD_PrintFloat2(float valor)
{
    if (valor < 0.0f)
        valor = 0.0f;
    if (valor > 9.99f)
        valor = 9.99f;

    uint16_t centesimos = (uint16_t)(valor * 100.0f + 0.5f);
    uint8_t inteiro = (uint8_t)(centesimos / 100U);
    uint8_t dec1 = (uint8_t)((centesimos / 10U) % 10U);
    uint8_t dec2 = (uint8_t)(centesimos % 10U);

    LCD_PrintChar((char)('0' + inteiro));
    LCD_PrintChar('.');
    LCD_PrintChar((char)('0' + dec1));
    LCD_PrintChar((char)('0' + dec2));
}

void LCD_PrintSigned3(int16_t valor)
{
    if (valor >= 0)
    {
        LCD_PrintChar('+');
    }
    else
    {
        LCD_PrintChar('-');
        valor = -valor;
    }

    if (valor > 999)
        valor = 999;

    uint8_t centena = (uint8_t)(valor / 100);
    uint8_t dezena = (uint8_t)((valor / 10) % 10);
    uint8_t unidade = (uint8_t)(valor % 10);

    LCD_PrintChar((char)('0' + centena));
    LCD_PrintChar((char)('0' + dezena));
    LCD_PrintChar((char)('0' + unidade));
}

void LCD_Clear(void)
{
    LCD_Write(ClearDisplay, RS_I);
}