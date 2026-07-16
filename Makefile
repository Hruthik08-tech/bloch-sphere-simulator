CC = gcc
CFLAGS = -Wall
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

main: main.c
	$(CC) $(CFLAGS) main.c -o main $(LIBS)

run: main
	./main

clean:
	rm -f main