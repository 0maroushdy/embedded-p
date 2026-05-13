# Makefile — ATmega32A speech recognition firmware
#
# Targets:
#   make            -> build .hex
#   make flash      -> flash via USBasp (edit PROGRAMMER if you use another)
#   make size       -> show flash + RAM usage
#   make clean

MCU         = atmega32
F_CPU       = 11059200UL
PROGRAMMER  = usbasp
BAUD        = -B 4
TARGET      = speechrec

CC          = avr-gcc
OBJCOPY     = avr-objcopy
SIZE        = avr-size
AVRDUDE     = avrdude

CFLAGS      = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra \
              -ffunction-sections -fdata-sections -std=gnu99
LDFLAGS     = -mmcu=$(MCU) -Wl,--gc-sections

SRC = main.c adc.c features.c classifier.c lcd.c uart.c
OBJ = $(SRC:.c=.o)

all: $(TARGET).hex size

$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

size: $(TARGET).elf
	$(SIZE) --mcu=$(MCU) --format=avr $<

flash: $(TARGET).hex
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) $(BAUD) -U flash:w:$<:i

# Fuses for external 11.0592 MHz crystal, no clock division
# Low fuse  = 0xFF (full-swing crystal, max startup)
# High fuse = 0xC9 (JTAG disabled, SPI enabled, no boot section, EEPROM preserved)
fuses:
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -U lfuse:w:0xFF:m -U hfuse:w:0xC9:m

clean:
	rm -f *.o *.elf *.hex

.PHONY: all flash fuses size clean
