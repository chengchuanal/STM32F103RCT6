# STM32F103RCT6 bare-metal template
# Toolchain: xpack arm-none-eabi-gcc / xpack make

TARGET      := stm32f103rct6
BUILD       := build
TOOLS       := ../tools

GCC_BIN     := $(TOOLS)/xpack-arm-none-eabi-gcc-15.2.1-1.1/bin
OPENOCD_BIN := $(TOOLS)/xpack-openocd-0.12.0-7/bin

CC      := $(GCC_BIN)/arm-none-eabi-gcc
OBJCOPY := $(GCC_BIN)/arm-none-eabi-objcopy
SIZE    := $(GCC_BIN)/arm-none-eabi-size
OPENOCD := $(OPENOCD_BIN)/openocd.exe

CMSIS_CORE := Drivers/CMSIS/Include
CMSIS_DEV  := Drivers/CMSIS/Device/ST/STM32F1xx/Include

MCU     := -mcpu=cortex-m3 -mthumb
DEFS    := -DSTM32F103xE -DHSE_VALUE=8000000U
INCLUDES := -ICore/Inc -I$(CMSIS_CORE) -I$(CMSIS_DEV)

CFLAGS  := $(MCU) $(DEFS) $(INCLUDES) -O2 -g3 -Wall -fdata-sections -ffunction-sections
CFLAGS  += -std=c11 -Wno-unused-parameter
LDFLAGS := $(MCU) -TSTM32F103RCT6.ld --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections
LDFLAGS += -lc -lm -lnosys

SOURCES := \
  Core/Src/main.c \
  Core/Src/syscalls.c \
  Drivers/CMSIS/Device/ST/STM32F1xx/Source/Templates/system_stm32f1xx.c

ASMSRC  := Drivers/CMSIS/Device/ST/STM32F1xx/Source/Templates/gcc/startup_stm32f103rc.s

OBJS := $(addprefix $(BUILD)/,$(notdir $(SOURCES:.c=.o))) $(BUILD)/startup.o

VPATH := Core/Src:Drivers/CMSIS/Device/ST/STM32F1xx/Source/Templates

.PHONY: all clean flash erase debug size help

all: $(BUILD)/$(TARGET).elf size

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/startup.o: $(ASMSRC) | $(BUILD)
	$(CC) $(MCU) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(OBJCOPY) -O ihex $@ $(BUILD)/$(TARGET).hex
	$(OBJCOPY) -O binary $@ $(BUILD)/$(TARGET).bin

size: $(BUILD)/$(TARGET).elf
	$(SIZE) $<

clean:
	rm -rf $(BUILD)

# ST-Link flash via OpenOCD
flash: $(BUILD)/$(TARGET).elf
	$(OPENOCD) -f interface/stlink.cfg -f target/stm32f1x.cfg \
	  -c "program $(BUILD)/$(TARGET).elf verify reset exit"

erase:
	$(OPENOCD) -f interface/stlink.cfg -f target/stm32f1x.cfg \
	  -c "init; reset halt; stm32f1x mass_erase 0; exit"

# GDB debug server (run in separate terminal, then connect with VS Code)
debug:
	$(OPENOCD) -f interface/stlink.cfg -f target/stm32f1x.cfg

help:
	@echo "Targets: all | clean | flash | erase | debug | size"
