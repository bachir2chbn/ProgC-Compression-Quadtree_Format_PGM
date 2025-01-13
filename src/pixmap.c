// #include <stdlib.h>
// #include <string.h>
// #include <math.h>

// #include <stdio.h>
// #include "pixmap.h"



// PGMImage * readPGM(const char * filename){
//     FILE * file = fopen(filename, "rb");
//     if (!file){
//         perror("erreur d'ouverture du fichier");
//         return NULL;
//     }
//     // Lire le code magique (format)
//     char format[3];
//     if(fscanf(file, "%2s", format) != 1 || strcmp(format, "P5") != 0){
//         fprintf(stderr, "Format non accepté ou fichier corrompu \n");
//         fclose(file);
//         return NULL;
//     }

//     //Ignorer le commentaires
//     char c ;
//     fgetc(file);
    
//     while((c = fgetc(file)) == '#'){
//         while (fgetc(file) != '\n');

//     }
//     ungetc(c, file); //Remettre le dernier carac lu dans le flux

//     //lire la larg, la haut et le niveaux de gris
//     int width, height, max_gray;
//     if(fscanf(file, "%d %d %d", &width, &height, &max_gray) != 3){
//         fprintf(stderr, "En-tete mal formé\n");
//         fclose(file);
//         return NULL;
//     }

//     if(max_gray != 255){
//         fprintf(stderr, "le niveau de gris n'est pas accepté\n");
//         fclose(file);
//         return NULL;
//     }
    
//     fgetc(file); // Ignorer le caractere de fin de la ligne d'entete

//     // Allouer de la memoire pour les pixels
//     unsigned char * pixmap = (unsigned char*)malloc(width * height);
//     if(!pixmap){
//         fprintf(stderr, "Echec de l'allocation dynamique pour les pixels\n");
//         fclose(file);
//         return NULL;
//     }

//     // Lire les pixels 
//     if(fread(pixmap, 1, width * height, file) != (size_t)(width * height)){
//         fprintf(stderr, "Erreur lors de la lecture des pixels\n");
//         free(pixmap);
//         fclose(file);
//         return NULL;
//     }
//     fclose(file);
//     // creer la structure PGMimage
//     PGMImage * image = (PGMImage * )malloc(sizeof(PGMImage));
//     if(!image){
//         fprintf(stderr, "Echec de l'allocation dynamique pour l'image\n");
//         free(pixmap);
//         return NULL;
//     }

//     image->width = width;
//     image->height = height;
//     image->max_gray = max_gray;
//     image->pixmap = pixmap;

//     return image;
    
// }

// int calculate_depth(int size) {
//     // Vérifier que la taille est une puissance de 2
//     if ((size & (size - 1)) != 0) {
//         fprintf(stderr, "Erreur : la taille doit être une puissance de 2\n");
//         return -1; // Retourner une valeur d'erreur
//     }

//     // Calculer la profondeur du quadtree
//     int depth = 0;
//     while (size > 1) {
//         size /= 2;
//         depth++;
//     }

//     return depth;
// }
// int calculate_total_nodes(int image_size) {
//     int levels = 0;
//     int size = image_size;
//     while (size > 1) {
//         levels++;
//         size /= 2;
//     }
//     return (pow(4, levels + 1) - 1) / 3;
// }

// void write_pgm_binary(const char* filename, unsigned char* pixmap, int width, int height, const char* compression_date, const char* decompression_date) {
//      FILE* file = fopen(filename, "wb");
//     if (!file) {
//         perror("Erreur lors de l'ouverture du fichier PGM");
//         return;
//     }

//     // Écrire l'en-tête
//     fprintf(file, "P5\n");
//     fprintf(file, "%d %d\n", width, height);
//     fprintf(file, "255\n");

//     // Écrire les pixels en binaire
//     fwrite(pixmap, sizeof(unsigned char), width * height, file);

//     fclose(file);
//     printf("Image sauvegardée dans %s\n", filename);
// }

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "pixmap.h"

// **Lire une image PGM en format binaire**
PGMImage* readPGM(const char* filename) {
    // Ouvrir le fichier en mode binaire
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return NULL;
    }

    // Lire le code magique (format) pour vérifier qu'il s'agit d'un fichier P5
    char format[3];
    if (fscanf(file, "%2s", format) != 1 || strcmp(format, "P5") != 0) {
        fprintf(stderr, "Format non accepté ou fichier corrompu\n");
        fclose(file);
        return NULL;
    }

    // Ignorer les commentaires (# jusqu'à la fin de la ligne)
    char c;
    fgetc(file);
    while ((c = fgetc(file)) == '#') {
        while (fgetc(file) != '\n');
    }
    ungetc(c, file); // Remettre le dernier caractère lu dans le flux

    // Lire les dimensions (largeur, hauteur) et le niveau maximal de gris
    int width, height, max_gray;
    if (fscanf(file, "%d %d %d", &width, &height, &max_gray) != 3) {
        fprintf(stderr, "En-tête mal formé\n");
        fclose(file);
        return NULL;
    }

    // Vérifier que le niveau de gris est accepté (255 attendu)
    if (max_gray != 255) {
        fprintf(stderr, "Niveau de gris non accepté\n");
        fclose(file);
        return NULL;
    }

    fgetc(file); // Ignorer le caractère de fin de la ligne d'en-tête

    // Allouer de la mémoire pour stocker les pixels
    unsigned char* pixmap = (unsigned char*)malloc(width * height);
    if (!pixmap) {
        fprintf(stderr, "Échec de l'allocation dynamique pour les pixels\n");
        fclose(file);
        return NULL;
    }

    // Lire les pixels depuis le fichier
    if (fread(pixmap, 1, width * height, file) != (size_t)(width * height)) {
        fprintf(stderr, "Erreur lors de la lecture des pixels\n");
        free(pixmap);
        fclose(file);
        return NULL;
    }
    fclose(file); // Fermer le fichier après lecture

    // Allouer et remplir la structure PGMImage
    PGMImage* image = (PGMImage*)malloc(sizeof(PGMImage));
    if (!image) {
        fprintf(stderr, "Échec de l'allocation dynamique pour l'image\n");
        free(pixmap);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->max_gray = max_gray;
    image->pixmap = pixmap;

    return image;
}

// **Calculer la profondeur d'un quadtree à partir de la taille d'une image**
int calculate_depth(int size) {
    // Vérifier que la taille est une puissance de 2
    if ((size & (size - 1)) != 0) {
        fprintf(stderr, "Erreur : la taille doit être une puissance de 2\n");
        return -1; // Retourner une valeur d'erreur
    }

    // Calculer la profondeur (niveaux du quadtree)
    int depth = 0;
    while (size > 1) {
        size /= 2;
        depth++;
    }

    return depth;
}

// **Calculer le nombre total de nœuds dans un quadtree**
int calculate_total_nodes(int image_size) {
    // Calculer le nombre de niveaux (log2 de la taille)
    int levels = 0;
    int size = image_size;
    while (size > 1) {
        levels++;
        size /= 2;
    }

    // Appliquer la formule pour le nombre total de nœuds
    return (pow(4, levels + 1) - 1) / 3;
}

// **Écrire une image PGM en format binaire**
void write_pgm_binary(const char* filename, unsigned char* pixmap, int width, int height) {
    // Ouvrir le fichier en mode binaire
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier PGM");
        return;
    }

    // Écrire l'en-tête du fichier PGM
    fprintf(file, "P5\n");                  // Format
    fprintf(file, "%d %d\n", width, height); // Dimensions de l'image
    fprintf(file, "255\n");                 // Niveau maximal de gris

    // Écrire les pixels en binaire
    fwrite(pixmap, sizeof(unsigned char), width * height, file);

    fclose(file); // Fermer le fichier
    printf("Image sauvegardée dans %s\n", filename);
}

void save_segmented_image(const char* filename, unsigned char* pixmap, int width, int height) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier PGM");
        return;
    }

    // Écrire l'en-tête PGM
    fprintf(file, "P5\n");
    fprintf(file, "%d %d\n", width, height);
    fprintf(file, "255\n");

    // Écrire les données des pixels
    fwrite(pixmap, sizeof(unsigned char), width * height, file);

    fclose(file);
    printf("Image segmentée sauvegardée dans %s\n", filename);
}
