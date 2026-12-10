TARGET := led
CROSS_COMPILE := arm-none-eabi-

CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
OBJDUMP := $(CROSS_COMPILE)objdump
SIZE := $(CROSS_COMPILE)size

MCU := -mcpu=cortex-m4 -mthumb
DEFS := -DSTM32F407xx
INC := -I.
CFLAGS := $(MCU) $(DEFS) $(INC) -Wall -O0 -g -ffunction-sections -fdata-sections
ASFLAGS := $(MCU) -Wall -g
LDFLAGS := $(MCU) -TSTM32F407IGHX_FLASH.ld -nostdlib -Wl,--gc-sections -Wl,-Map=$(TARGET).map

C_SRCS := $(wildcard *.c)
S_SRCS := $(wildcard *.s)
OBJS   := $(C_SRCS:.c=.o) $(S_SRCS:.s=.o)

.PHONY:all
all: $(TARGET).elf

$(TARGET).elf:$(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
	$(OBJCOPY) -O binary -S $@ $(TARGET).bin
	$(OBJDUMP) -D $@ > $(TARGET).dis
	$(SIZE) $@

%.o: %.s
	$(CC) $(ASFLAGS) -c -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

.PHONY: clean
.PHONY: flash
clean:
	rm -rf $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).dis $(TARGET).map

flash:
	STM32_Programmer_CLI -c port=SWD -w $(TARGET).bin 0x08000000 -v -rst
