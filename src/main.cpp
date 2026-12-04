#include <avr/io.h>
#include <util/delay.h>

#define TRUE 1

int main()
{
    DDRB = 0x00 | (1 << 5);

    while (TRUE)
    {
        PORTB |= (1 << 5);
        _delay_ms(1000);
        PORTB &= ~(1 << 5);
        _delay_ms(1000);
        // C:\Users\ellya\OneDrive\Documentos\PlatformIO\Projects\Projeto - C
    }
}