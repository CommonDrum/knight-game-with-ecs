CC = gcc
CFLAGS = -Wall -Isrc -Ilib
LDFLAGS = -lraylib -lm

SRC = src/main.c src/game.c src/input.c src/ai.c src/ui.c
OUT = mech-blade

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

clean:
	rm -f $(OUT)

.PHONY: all clean
