#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define RS_I 0
#define RS_D 1

#define LCD_Init               0x30
#define ClearDisplay           0x01
#define ReturnHome             0x02
#define EntryModeSet_Inc       0x06
#define EntryModeSet_Dec       0x04
#define DisplayCtr_OFF         0x08
#define DisplayCtr_ON          0x0C
#define DisplayCtr_CursorON    0x0E
#define DisplayCtr_CursorPisca 0x0F
#define FunctionSet_4          0x2C // Modo 4 bits, 2 linhas

void LCD_Config(void);
void LCD_Config4(void);
void LCD_Write(uint8_t Data, uint8_t D_I);
void LCD_SetCursor(uint8_t col, uint8_t row);
void LCD_Print(const char *texto);
void LCD_PrintChar(char c);

/**
 * @brief Imprime float positivo no formato "X.XX" (4 caracteres fixos, 0.00 a 9.99)
 */
void LCD_PrintFloat2(float valor);

/**
 * @brief Imprime inteiro com sinal no formato "+000" ou "-000" (4 caracteres fixos)
 */
void LCD_PrintSigned3(int16_t valor);

void LCD_Clear(void);

#endif