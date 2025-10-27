#dependencies avrdude avr-gcc
MCU      = atmega328p
F_CPU    = 16000000UL
PORT     = /dev/ttyACM0 #may have to be chhanged
BAUD     = 115200

CC       = avr-gcc 
OBJCOPY  = avr-objcopy
SIZE     = avr-size

CFLAGS   = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=c11 -ffreestanding \
           -Wall -Wextra -Werror -ffunction-sections -fdata-sections
LDFLAGS  = -Wl,--gc-sections -Wl,-Map,build/app.map

SRC      = src/main.c src/hal/timer0.c src/hal/uart.c src/hal/button.c
OBJ      = $(SRC:.c=.o)

all: build/app.hex

build/app.elf: $(OBJ)
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
	$(SIZE) -C --mcu=$(MCU) $@

build/app.hex: build/app.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

#Use avrdude to flash
flash: build/app.hex
	avrdude -v -p m328p -c arduino -P $(PORT) -b $(BAUD) -D -U flash:w:$<:i

clean:
	rm -rf build src/**/*.o src/*.o

.PHONY: all flash clean
