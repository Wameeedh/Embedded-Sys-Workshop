#include <avr/io.h>

void setup() {
    DDRB |= (1 << PB5);
    PORTB &= ~(1 << PB5);
    // Serial.begin(115200);
    // Serial.print("DDRB address = 0x");
    // Serial.println((uintptr_t)&DDRB, HEX);
    // Serial.print("PORTB address = 0x");
    // Serial.println((uintptr_t)&PORTB, HEX);
}

void loop() {
    PORTB ^= (1 << PB5);

    // Serial.print("PORTB = 0x");
    // Serial.println(PORTB, HEX);
    
    for (volatile uint32_t i = 0; i < 500000UL; i++) {
        asm volatile("nop");
    }
}