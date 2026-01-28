CC := gcc
CFLAGS := `sdl2-config --libs --cflags` -ggdb3 -O0 -Iinc --std=c11 -lSDL2_image -lSDL2_ttf -lm
HDRS := 
SRCS := main.c
OBJS := $(SRCS:.c=.o)
EXEC := game

all:
	$(CC) -o bin/$(EXEC) src/*.c $(CFLAGS) 

debug:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file="log.txt" ./game

clean:
	rm -rf bin/$(EXEC) $(OBJS)
