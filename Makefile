SRCS := $(wildcard *.c src/*.c)

app: $(SRCS)
	gcc -o app $(SRCS) -I./lib -I./src -lraylib -lm

clean:
	rm -f app

run:
	./app