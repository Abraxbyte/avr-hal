#pragma once
#include <avr/io.h>
#include <stdint.h>

//struct of button, useful info
typedef struct {
  volatile uint8_t *pin; //pinx register address
  uint8_t bit;           //bit number
  uint8_t stable;        
  uint8_t history;       //last 8 samples
  uint8_t pressed_edge;  //1 when 0->1
  uint8_t released_edge; //1 when 1->0
} Button;

void button_init(Button *b, volatile uint8_t *pin, uint8_t bit);
void button_tick(Button *b);
