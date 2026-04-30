CC      := gcc
CFLAGS  := -Wall -Wextra -I./src -I./lib
LDFLAGS := -lraylib -lm
TARGET  := app
BUILD   := build

SRCS := main.c $(shell find src -name '*.c')
OBJS := $(SRCS:%.c=$(BUILD)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean debug

all: $(TARGET)

debug: CFLAGS += -g -O0 -DDEBUG
debug: clean $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(DEPS)
