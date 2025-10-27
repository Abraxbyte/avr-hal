I set myself the challenge to implement the following on an ATmega8A (found on Arduino UNO R3)
  -Timer
  -UART RX/TX with buffer
  -Basic GPIO
  -Debouncer


I also tried to stick to low resource paradigms, such as:
-Direct register access
-Interrupt-driven 
-Static allocation
-Mimizing abstraction layers (bare-metal)
-Minimal memory usage

The following documentation has been indispensible:

https://onlinedocs.microchip.com/oxy/GUID-80B1922D-872B-40C8-A8A5-0CBE009FD908-en-US-3/index.html
