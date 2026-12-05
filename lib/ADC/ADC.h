#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/**
 * @brief inicia o ADC
 */
void ADC_init(void);

/***
 * 
 */
uint16_t ADC_read(uint8_t channel);

#endif // ADC_H