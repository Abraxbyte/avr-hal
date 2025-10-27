#include <avr/interrupt.h>
#include "hal/gpio.h"
#include "hal/timer0.h"
#include "hal/button.h"
#include "hal/uart.h"

//delay function, timer0 needs to be initialised first
static void delay_ms(uint32_t ms){
  uint32_t start = ticks_ms();
  while ((ticks_ms() - start) < ms){
  ////////////////sleeeeeeeep///////
  }
}

static Button btn1;

//some tests of code
int main(void){
  //test blinking led on pin 13
  gpio_mode_output(&DDRB, 5);
  gpio_clear(&PORTB, 5);

  timer0_init_1khz();
  uart_init(115200);

  //init button
  gpio_mode_input(&DDRD, 2);       //PD2 is input
  gpio_pullup(&PORTD, 2, 1);       //set pull up
  button_init(&btn1, &PIND, 2);    //pin reg and 2bit

  sei(); //set I-BIt

  const char *hello = "AVR HAL up\r\n";
  uart_write((const uint8_t*)hello, 12);

  while(1){
    // blink at 2 Hz
    gpio_toggle(&PORTB, 5);
    delay_ms(50);
    // echo any received byte
    int c = uart_read_byte();
    if(c >= 0){ uint8_t b = (uint8_t)c; 
      uart_write(&b, 1);
    }
  // handle button events
    if(btn1.pressed_edge){
      const char *msg = "pressed\r\n";
      uart_write((const uint8_t*)msg, 9);
      btn1.pressed_edge = 0; //clear flag
    }
//uint8_t button_released(const Button *b);
    if(btn1.released_edge){
      const char *msg = "released\r\n"; //carriage return
      uart_write((const uint8_t*)msg, 10);
      btn1.released_edge = 0; // clear flag
    }
  }
}
