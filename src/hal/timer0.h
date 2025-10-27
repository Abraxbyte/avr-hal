//1khz tick, debouncing base 
#pragma once
#include <stdint.h>

void timer0_init_1khz(void);
uint32_t ticks_ms(void);
