//use 1 KHz timer interrupt as 1ms tick to debounce buttonouses 1 kHz timer interrupt as a 1 ms tick to debounce buttons when register becomes 0x00 or 0xFF input is stable.
#include "button.h"

//Initialise button 
void button_init(Button *b, volatile uint8_t *pin, uint8_t bit) {
  b->pin = pin;
  b->bit = bit;
  b->history = 0xFF;   //assumes was released!
  b->stable = 1;
  b->pressed_edge = 0;
  b->released_edge = 0;
}

void button_tick(Button *b) {
  uint8_t sample = ((*b->pin & (1<<b->bit)) ? 1 : 0);
  b->history = (b->history << 1) | sample;
  //consider stable signal when 2 bytes 0 or 1
  if (b->history == 0x00 && b->stable != 0) {
    b->stable = 0;
    b->released_edge = 1;
  } else if (b->history == 0xFF && b->stable != 1) {
    b->stable = 1;
    b->pressed_edge = 1;
  }
}

