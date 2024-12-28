CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS = -lm

SRC = src/main.c src/quadtree.c src/file_utile.c src/pixmap.c src/compression.c src/decompression.c
OBJ = $(SRC:.c=.o)

all: prog

prog: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(OBJ) prog

# Dépendances explicites
src/main.o: include/quadtree.h include/file_utile.h include/pixmap.h
src/quadtree.o: include/quadtree.h
src/file_utile.o: include/file_utile.h
src/pixmap.o: include/pixmap.h
src/compression.o: include/compression.h include/quadtree.h
src/decompression.o: include/decompression.h include/quadtree.h
