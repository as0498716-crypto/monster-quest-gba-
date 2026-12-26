TARGET  := monster_quest
BUILD   := build
SOURCES := src

include $(DEVKITARM)/gba_rules

CFLAGS  := -mthumb -mthumb-interwork -O2 -Wall -I$(DEVKITPRO)/libtonc/include
LDFLAGS := -mthumb -mthumb-interwork -specs=gba.specs -L$(DEVKITPRO)/libtonc/lib -ltonc

CFILES  := $(foreach dir,$(SOURCES),$(wildcard $(dir)/*.c))
OFILES  := $(addprefix $(BUILD)/,$(notdir $(CFILES:.c=.o)))

all: $(TARGET).gba

$(TARGET).gba: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	gbafix $@

$(BUILD)/$(TARGET).elf: $(OFILES)
	@mkdir -p $(BUILD)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/%.o: $(SOURCES)/%.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET).gba
