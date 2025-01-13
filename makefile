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

# CC = gcc
# CFLAGS = -Wall -Wextra -std=c99 -Iinclude
# LDFLAGS = -lm

# # Liste des fichiers sources
# SRC = src/main.c src/quadtree.c src/file_utile.c src/pixmap.c src/compression.c src/decompression.c
# OBJ = $(SRC:.c=.o)

# # Nom de l'exécutable
# TARGET = codec

# # Règle par défaut
# all: $(TARGET)

# # Génération de l'exécutable
# $(TARGET): $(OBJ)
# 	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# # Nettoyage
# clean:
# 	rm -f $(OBJ) $(TARGET)

# # Dépendances explicites
# src/main.o: include/quadtree.h include/file_utile.h include/pixmap.h include/compression.h include/decompression.h
# src/quadtree.o: include/quadtree.h
# src/file_utile.o: include/file_utile.h
# src/pixmap.o: include/pixmap.h
# src/compression.o: include/compression.h include/quadtree.h
# src/decompression.o: include/decompression.h include/quadtree.h


# #include <stdio.h>
# #include <stdlib.h>
# #include "pixmap.h"
# #include <math.h>
# #include <string.h>
# #include "decompression.h"

# #include "compression.h"

# int main()
# {
#     // const char *filename = "PGM/boat.512.pgm";  // Nom du fichier PGM
#     // const char *filenameout = "myboat.512.qtc"; // Nom du fichier PGM

#     // PGMImage *image = readPGM(filename);
#     // if (!image)
#     // {
#     //     fprintf(stderr, "Erreur lors de la lecture de l'image\n");
#     //     return 1;
#     // }
    
#     // encode_pgm_to_qtc(filename, filenameout,0.0);

#     // Allouer le <itableau pour le quadtree
#     // Quadtree  *quadtree = malloc(sizeof(Quadtree));
#     // // Calculer le nombre total de nœuds
    
#     // quadtree->size = calculate_total_nodes(image->width);
#     // printf("aaaaaaaaaa\n");
#     // quadtree->depth = calculate_depth(image->width);
#     // quadtree->nodes = (Node *)malloc(quadtree->size * sizeof(Node));
#     // if (!quadtree->nodes)
#     // {
#     //     perror("Erreur d'allocation pour le quadtree");
#     //     return 1;
#     // }
    
#     // int a = pow(2,quadtree->depth);
#     // int b = calculate_total_nodes(a);
#     // printf("le tot = %d \n",b);
#     // // Construire le quadtree
#     // quadtree->nodes = build_quadtree_suffix(quadtree, image->pixmap, 0, 0, image->width, image->width, 0);
#     // printf("Quadtree construit avec succès !\n");
#     // printf("depth = %d \n", quadtree->depth);
#     // for (int i=0; i<10;i++){
#     //     printf("m=%d e = %d u = %d\n",quadtree->nodes[i].m,quadtree->nodes[i].e,quadtree->nodes[i].u);

#     // }


#     // int size = image->width;// Calcul de la taille


#     // double  sigma = calculate_medvar_maxvar(&quadtree);
#     // filtrage_quadtree(quadtree.nodes,calculate_total_nodes(image->width),sigma,1.3);
#     // write_quadtree_compressed(filenameout, quadtree, image->width);

#     Quadtree * quadtreeLue = decode_qtc("QTC.lossless/boat.512.qtc"); //QTC.lossless/cells.512.qtc

    
   
#     int po = pow(2,quadtreeLue->depth);
#     printf("taille = %d\n",po*po);
#     int c = calculate_total_nodes(po);
#     // printf("le depth Lue = %d \n",quadtreeLue->depth);
#     unsigned char * pixmap = (unsigned char*)malloc(500*500);
#     printf("taille pix= %d\n",strlen(pixmap));
#     // for (int i=0; i<10;i++){
#     //     printf("LUE m=%d e = %d u = %d\n",quadtreeLue->nodes[i].m,quadtreeLue->nodes[i].e,quadtreeLue->nodes[i].u);

#     // }

#     reconstruct_pixmap(quadtreeLue, pixmap, 500, 0, 0, 0, 500);    
#     // for (int i = 0; i < strlen(pixmap); i++)
#     // {
#     //     printf("m = %d\n", pixmap[i]);
#     // }
    
#     // draw_segmentation_grid(quadtreeLue, pixmap, po, 0, 0, 0, po); // Haut gauche

#     // const char* compression_date = "Wed Jan 10 12:30:00 2025";
#     // const char* decompression_date = "Wed Jan 10 12:35:00 2025";
#     write_pgm_binary("Mypeng.512.pgm", pixmap, 500, 500);
   
    
    
#     // free(quadtreeLue->nodes);
#     // free(quadtreeLue);
#     // free(pixmap);


#     free(quadtreeLue);
#     free(pixmap);


#     return 0;
# }

