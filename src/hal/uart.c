#include "uart.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

//rx and tx buffer sizes
#define UART_RX_SZ 64
#define UART_TX_SZ 64
//masks for ring buffer 
#define RX_MASK (UART_RX_SZ-1) 
#define TX_MASK (UART_TX_SZ-1)
//
static volatile uint8_t rx_buf[UART_RX_SZ], tx_buf[UART_TX_SZ];
static volatile uint8_t rx_head, rx_tail, tx_head, tx_tail;

//initialise uart
void uart_init(uint32_t baud){
  UCSR0A = (1<<U2X0); //enables double speed mode
  uint16_t ubrr = (F_CPU/(8UL*baud)) - 1;//compute divider for the selected baud
  UBRR0H = (uint8_t)(ubrr >> 8);//high byte of divider
  UBRR0L = (uint8_t)(ubrr & 0xFF);//low byte df divider
  UCSR0B = (1<<RXEN0) | (1<<TXEN0) | (1<<RXCIE0);   //enable rx/tx + r xinterrupt
  UCSR0C = (1<<UCSZ01) | (1<<UCSZ00);               //8n1
}

//triggered if RXCIE0=1 and I-Bit set
ISR(USART_RX_vect){
  uint8_t d = UDR0; //when full byte arrives(RXCIE0 is set)-> its sent to UDR0
  uint8_t nh = (rx_head + 1) & RX_MASK; //next head calculated (withcircularbuffer)
  //if nh=tail then drop
  if(nh != rx_tail){
    rx_buf[rx_head] = d; 
    rx_head = nh; 
  } 
}

//send (not if  transiotions from empty to non empty *need to trigger*)
ISR(USART_UDRE_vect){
  if(tx_tail == tx_head){
    UCSR0B &= ~(1<<UDRIE0); //deactivate interrupt on data reg empty 
    return; 
  }
  UDR0 = tx_buf[tx_tail]; //load next byte to data register (shifted out)
  tx_tail = (tx_tail + 1) & TX_MASK; //update tail
}

//snapshot number of bytes waiting
int uart_available(void){
  uint8_t head = rx_head;
  uint8_t tail = rx_tail;
  return (head - tail) & RX_MASK;
}

int uart_read_byte(void){
  int r = -1; //default no data
  //disable interrupts and restore prior I-bit on exit
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){ 
    if(rx_tail != rx_head){
      r = rx_buf[rx_tail]; //store bufffer to r
      rx_tail = (rx_tail + 1) & RX_MASK; //update tail
    }
  }
  return r;
}

//snapshot of free space in transmit
static int tx_space(void){
  uint8_t head = tx_head;
  uint8_t tail = tx_tail;
  return ((tail - head - 1) & TX_MASK);//one byte left empty rule
}

int uart_write_byte(uint8_t b){
  int s = -1; //default: block/no space
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
    if(tx_space()){
      tx_buf[tx_head] = b; 
      tx_head = (tx_head + 1) & TX_MASK; //advance head
      UCSR0B |= (1<<UDRIE0);//set interrupt when empty 
      s = 0;
    }
  }
  return s;
}
//tries to write multiple bytes from buf to TX ring buffer
size_t uart_write(const uint8_t *buf, size_t len){
  size_t n=0;
  for(size_t i=0; i<len; ++i){
    if(uart_write_byte(buf[i]) != 0) break;
    n++;
  }
  return n;
}
