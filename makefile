# ---------------------------------------------------------
# Makefile - Projet Compression/Decompression d'images PGM
# Auteur : CHIBANE Boualem (bachir2chbn)
# Date   : 2024
# Description : Compilation du projet de compression d'images
#               PGM en format QTC a l'aide de Quadtree.
# ---------------------------------------------------------

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS = -lm

SRC = src/main.c src/quadtree.c src/file_utile.c src/pgm.c src/compression.c src/decompression.c
OBJ = $(SRC:src/%.c=obj/%.o)  # Les fichiers objets seront dans le dossier obj/

all: prog

prog: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Générer les fichiers objets dans obj/
obj/%.o: src/%.c
	@mkdir -p obj  # Créer le répertoire obj/ s'il n'existe pas
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj/ prog

# Dépendances explicites
obj/main.o: include/quadtree.h include/file_utile.h include/pgm.h
obj/quadtree.o: include/quadtree.h
obj/file_utile.o: include/file_utile.h
obj/pgm.o: include/pgm.h
obj/compression.o: include/compression.h include/quadtree.h
obj/decompression.o: include/decompression.h include/quadtree.h
