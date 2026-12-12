TARGET := exti
CROSS_COMPILE := arm-none-eabi-

CC := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
OBJDUMP := $(CROSS_COMPILE)objdump
SIZE := $(CROSS_COMPILE)size

INCDIRS := 	projects \
			bsp/led \
			bsp/clk \
			bsp/key \
			bsp/systick \
			bsp/exti \
			cmsis \
			driver

SRCDIRS :=	projects \
			bsp/led \
			bsp/clk \
			bsp/key \
			bsp/systick \
			bsp/exti \
			driver

INCLUDE := $(patsubst %, -I %,$(INCDIRS))

SFILES := $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.S))
CFILES := $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))

SFILESNODIR := $(notdir $(SFILES))
CFILESNODIR := $(notdir $(CFILES))

SOBJSNODIR := $(SFILESNODIR:.S=.o)
COBJSNODIR := $(CFILESNODIR:.c=.o)

SOBJS	:= $(addprefix objs/, $(SOBJSNODIR))
COBJS	:= $(addprefix objs/, $(COBJSNODIR))

OBJS   := $(SOBJS) $(COBJS)

VPATH := $(SRCDIRS)

MCU := -mcpu=cortex-m4 -mthumb
DEFS := -DSTM32F407xx
CFLAGS := $(MCU) $(DEFS) $(INCLUDE) -Wall -O0 -g -ffunction-sections -fdata-sections
ASFLAGS := $(MCU) -Wall -g
LDFLAGS := $(MCU) -TSTM32F407IGHX_FLASH.ld -nostdlib -Wl,--gc-sections -Wl,-Map=$(TARGET).map

.PHONY:all
all: $(TARGET).elf

$(TARGET).elf:$(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
	$(OBJCOPY) -O binary -S $@ $(TARGET).bin
	$(OBJDUMP) -D $@ > $(TARGET).dis
	$(SIZE) $@

$(SOBJS): objs/%.o: %.S
	$(CC) $(ASFLAGS) -c -o $@ $<

$(COBJS): objs/%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

.PHONY: clean
.PHONY: flash
clean:
	rm -rf $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).dis $(TARGET).map

flash:
	STM32_Programmer_CLI -c port=SWD -w $(TARGET).bin 0x08000000 -v -rst
