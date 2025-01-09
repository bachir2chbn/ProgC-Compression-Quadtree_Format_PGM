#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <stdio.h>
#include "pixmap.h"



PGMImage * readPGM(const char * filename){
    FILE * file = fopen(filename, "rb");
    if (!file){
        perror("erreur d'ouverture du fichier");
        return NULL;
    }
    // Lire le code magique (format)
    char format[3];
    if(fscanf(file, "%2s", format) != 1 || strcmp(format, "P5") != 0){
        fprintf(stderr, "Format non accepté ou fichier corrompu \n");
        fclose(file);
        return NULL;
    }

    //Ignorer le commentaires
    char c ;
    fgetc(file);
    
    while((c = fgetc(file)) == '#'){
        while (fgetc(file) != '\n');

    }
    ungetc(c, file); //Remettre le dernier carac lu dans le flux

    //lire la larg, la haut et le niveaux de gris
    int width, height, max_gray;
    if(fscanf(file, "%d %d %d", &width, &height, &max_gray) != 3){
        fprintf(stderr, "En-tete mal formé\n");
        fclose(file);
        return NULL;
    }

    if(max_gray != 255){
        fprintf(stderr, "le niveau de gris n'est pas accepté\n");
        fclose(file);
        return NULL;
    }
    
    fgetc(file); // Ignorer le caractere de fin de la ligne d'entete

    // Allouer de la memoire pour les pixels
    unsigned char * pixmap = (unsigned char*)malloc(width * height);
    if(!pixmap){
        fprintf(stderr, "Echec de l'allocation dynamique pour les pixels\n");
        fclose(file);
        return NULL;
    }

    // Lire les pixels 
    if(fread(pixmap, 1, width * height, file) != (size_t)(width * height)){
        fprintf(stderr, "Erreur lors de la lecture des pixels\n");
        free(pixmap);
        fclose(file);
        return NULL;
    }
    fclose(file);
    // creer la structure PGMimage
    PGMImage * image = (PGMImage * )malloc(sizeof(PGMImage));
    if(!image){
        fprintf(stderr, "Echec de l'allocation dynamique pour l'image\n");
        free(pixmap);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->max_gray = max_gray;
    image->pixmap = pixmap;

    return image;
    
}

int calculate_depth(int size) {
    // Vérifier que la taille est une puissance de 2
    if ((size & (size - 1)) != 0) {
        fprintf(stderr, "Erreur : la taille doit être une puissance de 2\n");
        return -1; // Retourner une valeur d'erreur
    }

    // Calculer la profondeur du quadtree
    int depth = 0;
    while (size > 1) {
        size /= 2;
        depth++;
    }

    return depth;
}
int calculate_total_nodes(int image_size) {
    int levels = 0;
    int size = image_size;
    while (size > 1) {
        levels++;
        size /= 2;
    }
    return (pow(4, levels + 1) - 1) / 3;
}

void write_pgm_binary(const char* filename, unsigned char* pixmap, int width, int height, const char* compression_date, const char* decompression_date) {
     FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier PGM");
        return;
    }

    // Écrire l'en-tête
    fprintf(file, "P5\n");
    fprintf(file, "%d %d\n", width, height);
    fprintf(file, "255\n");

    // Écrire les pixels en binaire
    fwrite(pixmap, sizeof(unsigned char), width * height, file);

    fclose(file);
    printf("Image sauvegardée dans %s\n", filename);
}

