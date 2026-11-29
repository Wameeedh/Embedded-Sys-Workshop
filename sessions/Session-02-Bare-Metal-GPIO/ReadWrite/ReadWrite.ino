#include <avr/io.h>

void setup()
{
  DDRB |= (1 << PB5);    // Configure LED as output (D13)
  DDRD &= ~(1 << PD2);   // Configure button as input (D2)
  PORTD |= (1 << PD2);   // Enable internal pull-up resistor
}

void loop()
{
  if ( !( PIND & (1 << PD2) ) ) {
    PORTB |= (1 << PB5);    // Turn LED ON
  } else {
    PORTB &= ~(1 << PB5);   // Turn LED OFF
  }
}