/**
 * @file pgm.h
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Declarations des structures et fonctions pour la gestion des images PGM.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier contient la definition de la structure PGMImage ainsi que les
 * prototypes des fonctions de lecture/ecriture PGM et de calcul lies au quadtree.
 */

#ifndef PGM_H
#define PGM_H

typedef struct{
    int width;
    int height;
    int max_gray;
    unsigned char * pixmap;
}PGMImage;

PGMImage * readPGM(const char * filename);
int calculate_depth(int size);
void write_pgm_binary(const char* filename, unsigned char* pixmap, int width, int height) ;
int calculate_total_nodes(int image_size) ;
#endif
