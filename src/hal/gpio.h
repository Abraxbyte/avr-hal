//basic gpio functionality, inline to reduce size, allows defining of pins later, cleaner, ram obviously volatile
//EXAMPLE:
//gpio_mode_output(&DDRB, 5);
////gpio_clear(&PORTB, 5);
#pragma once
#include <avr/io.h> //device specific defs
#define BIT(b) (1U << (b)) //simplifies a lot of actions, shifts 

//dunno if these are useful enough
static inline void gpio_set   (volatile uint8_t *port, uint8_t bit){ *port |=  BIT(bit); }
static inline void gpio_mode_input (volatile uint8_t *ddr, uint8_t bit){ *ddr &= ~BIT(bit); }
static inline void gpio_mode_output(volatile uint8_t *ddr, uint8_t bit){ *ddr |=  BIT(bit); }
static inline void gpio_pullup(volatile uint8_t *port, uint8_t bit, uint8_t on){
  if(on) *port |= BIT(bit); else *port &= ~BIT(bit);
}
static inline void gpio_clear (volatile uint8_t *port, uint8_t bit){ *port &= ~BIT(bit); }
static inline void gpio_toggle(volatile uint8_t *port, uint8_t bit){ *port ^=  BIT(bit); }
