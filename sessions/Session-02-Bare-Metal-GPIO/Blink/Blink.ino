#include <avr/io.h>

void setup() {
    DDRB |= (1 << PB5);
    PORTB &= ~(1 << PB5);
}

void loop() {
    PORTB ^= (1 << PB5);

    for (volatile uint32_t i = 0; i < 500000UL; i++) {
        asm volatile("nop");
    }
}