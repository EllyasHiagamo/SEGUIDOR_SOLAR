#include "ADC.h"
#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>

void ADC_init(void)
{
    // definindo a tensão de referência 5V (AVCC)
    // e alinhamento à esquerda (ADCH), usaremos apenas a precisão de  8 bits.
    // MUX = 0000, inicia convertendeo a entrada do canal 0
    ADMUX = (1 << REFS0) | (1 << ADLAR);
    /*Habilitando o ADC para o registrador A
    Definindo o preescaler como 128 com ADPS2, ADPS1 e ADPS0*/
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t ADC_read(uint8_t channel)
{
    // define qual é o canal de leitura pelo multiplexador
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    // habilita a conversão
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC))
    {
        // aguarda a conversão terminar
    }

    // retorna o ADC já processado
    return ADCH;
}
