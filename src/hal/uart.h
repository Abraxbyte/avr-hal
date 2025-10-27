//interrupt driven, fixed ring buffers
#pragma once
#include <stdint.h>
#include <stddef.h>

void uart_init(uint32_t baud);
size_t uart_write(const uint8_t *buf, size_t len);  // non-blocking
int    uart_write_byte(uint8_t b);                  // returns -1 if full
int    uart_read_byte(void);                        // returns -1 if empty
int    uart_available(void);
