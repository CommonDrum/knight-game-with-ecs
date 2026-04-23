CC       := gcc
BUILD    := build
TARGET   := mech-blade

CFLAGS_COMMON  := -std=c11 -Wall -Wextra -Wpedantic -Wshadow \
                  -Wstrict-prototypes -Wmissing-prototypes \
                  -Wno-unused-parameter -I./src -isystem ./lib -MMD -MP
CFLAGS_DEBUG   := -g3 -O0 -DDEBUG -fsanitize=address,undefined -fno-omit-frame-pointer
CFLAGS_RELEASE := -O2 -DNDEBUG
LDFLAGS        := -lraylib -lm
LDFLAGS_DEBUG  := -fsanitize=address,undefined

SRCS         := $(wildcard src/*.c)
OBJS_DEBUG   := $(SRCS:src/%.c=$(BUILD)/debug/%.o)
OBJS_RELEASE := $(SRCS:src/%.c=$(BUILD)/release/%.o)
DEPS         := $(OBJS_DEBUG:.o=.d) $(OBJS_RELEASE:.o=.d)

.PHONY: all debug release run format cdb clean help
.DEFAULT_GOAL := debug

debug:   $(BUILD)/debug/$(TARGET)
release: $(BUILD)/release/$(TARGET)
all:     debug release

$(BUILD)/debug/$(TARGET): $(OBJS_DEBUG)
	$(CC) -o $@ $^ $(LDFLAGS) $(LDFLAGS_DEBUG)

$(BUILD)/release/$(TARGET): $(OBJS_RELEASE)
	$(CC) -o $@ $^ $(LDFLAGS)

$(BUILD)/debug/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS_COMMON) $(CFLAGS_DEBUG) -c $< -o $@

$(BUILD)/release/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS_COMMON) $(CFLAGS_RELEASE) -c $< -o $@

run: debug
	./$(BUILD)/debug/$(TARGET)

format:
	clang-format -i src/*.c src/*.h

cdb:
	bear -- $(MAKE) -B debug

clean:
	rm -rf $(BUILD) compile_commands.json

help:
	@echo "Targets:"
	@echo "  debug (default)  build with sanitizers + debug symbols"
	@echo "  release          build with -O2 -DNDEBUG"
	@echo "  run              build debug and run"
	@echo "  format           clang-format -i src/*.{c,h}"
	@echo "  cdb              regenerate compile_commands.json (needs bear)"
	@echo "  clean            remove build/ and compile_commands.json"

-include $(DEPS)
