/**
 * @file pgm.c
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Implementation des fonctions de gestion des images PGM.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier implemente la lecture et l'ecriture de fichiers PGM (format P5),
 * ainsi que les fonctions de calcul de profondeur du quadtree et du nombre
 * total de noeuds a partir de la taille de l'image.
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "pgm.h"

// **Lire une image PGM en format binaire**
/**
 * @brief Lit une image PGM en format binaire.
 *
 * Cette fonction lit un fichier PGM (format P5) et charge ses dimensions, le niveau
 * maximal de gris, et les pixels dans une structure `PGMImage`.
 *
 * @param filename Nom du fichier PGM à lire.
 * @return PGMImage* Pointeur vers une structure contenant l'image lue, ou NULL en cas d'erreur.
 *
 * @note Le fichier doit être au format P5, avec un niveau de gris maximal de 255.
 *       La mémoire allouée pour l'image doit être libérée après utilisation.
 */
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
/**
 * @brief Calcule la profondeur d'un quadtree à partir de la taille de l'image.
 *
 * Cette fonction détermine le nombre de niveaux d'un quadtree en fonction
 * de la taille de l'image (supposée être une puissance de 2).
 *
 * @param size Taille de l'image (largeur ou hauteur).
 * @return int La profondeur du quadtree, ou -1 si la taille n'est pas une puissance de 2.
 */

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

// **Calculer le nombre total de nœuds dans un quadtree à partir de l'image**
/**
 * @brief Calcule le nombre total de nœuds dans un quadtree.
 *
 * Cette fonction calcule le nombre total de nœuds nécessaires pour représenter
 * une image en quadtree, en fonction de sa taille.
 *
 * @param image_size Taille de l'image (largeur ou hauteur).
 * @return int Le nombre total de nœuds, ou -1 en cas de taille invalide.
 *
 * @note La taille de l'image doit être une puissance de 2 et positive.
 */

int calculate_total_nodes(int image_size) {
    // Vérification des paramètres : image_size doit être une puissance de 2 et > 0    
    if (image_size <= 0 || (image_size & (image_size - 1)) != 0) {
        fprintf(stderr, "Erreur : La taille de l'image (%d) doit être une puissance de 2 et positive.\n", image_size);
        return -1; // Indique une erreur
    }
    // Calculer le nombre de niveaux (log2 de la taille)
    int levels = 0;
    int size = image_size;
    while (size > 1) {
        levels++;
        size /= 2;
    }

    // Appliquer la formule pour le nombre total de nœuds
    int total_nodes = (pow(4, levels + 1) - 1) / 3;

    return total_nodes;
}

// **Écrire une image PGM en format binaire**
/**
 * @brief Écrit une image PGM en format binaire.
 *
 * Cette fonction enregistre un tableau de pixels (pixmap) dans un fichier
 * PGM au format binaire (P5).
 *
 * @param filename Nom du fichier PGM à écrire.
 * @param pixmap Tableau de pixels représentant l'image.
 * @param width Largeur de l'image en pixels.
 * @param height Hauteur de l'image en pixels.
 *
 * @note Le fichier résultant suit le format P5, avec un niveau maximal de gris de 255.
 *       Les paramètres doivent être valides (dimensions positives, pixmap non NULL).
 */

void write_pgm_binary(const char* filename, unsigned char* pixmap, int width, int height) {
    // Vérification des paramètres
    if (!filename || !pixmap || width <= 0 || height <= 0) {
        fprintf(stderr, "Erreur : Paramètres invalides pour write_pgm_binary\n");
        return;
    }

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
    size_t pixel_count = width * height;
    size_t written = fwrite(pixmap, sizeof(unsigned char), pixel_count, file);
    if (written != pixel_count) {
        fprintf(stderr, "Erreur : Échec lors de l'écriture des pixels dans %s\n", filename);
        fclose(file);
        return;
    }

    fclose(file); // Fermer le fichier
    printf("Image sauvegardée dans %s\n", filename);
}

