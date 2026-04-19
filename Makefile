app: main.c
	gcc -o app main.c -I./lib -I./src -lraylib -lm
