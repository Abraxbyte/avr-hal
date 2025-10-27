#include "timer0.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile uint32_t g_ms;

//init timer with prscale 64, CTC, TOP of 249, interrupt on (of course)
void timer0_init_1khz(void){
  TCCR0A = (1<<WGM01); //set CTC mode (clear timer on compare match)
  TCCR0B = 0; 
  OCR0A  = 249; //TOP value
  TCNT0  = 0; //timer (count) value
  TIFR0  = (1<<OCF0A); //clear pending flag, set on match (TCNT0=OCR0A)
  TIMSK0 = (1<<OCIE0A); //set interrupt on
  TCCR0B = (1<<CS01) | (1<<CS00); // prescale 64
}

//ms clock, run every ctc interrupt
ISR(TIMER0_COMPA_vect){
  g_ms++;
}

//disable interrupt and read
uint32_t ticks_ms(void){
  uint32_t t;
  uint8_t sreg = SREG; //store for recovery befroe RETI
  cli(); //have to pause because non atomic (32-bit read on an 8-bit AVR)
  t = g_ms;
  SREG = sreg;
  return t;
}
