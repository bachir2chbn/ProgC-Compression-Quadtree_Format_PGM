/**
 * @file quadtree.h
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Declarations des structures et fonctions pour la gestion du Quadtree.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier definit les structures Node et Quadtree ainsi que les prototypes
 * des fonctions de construction, reconstruction et manipulation du quadtree.
 */

#ifndef QUADTREE_H
#define QUADTREE_H
#include"pgm.h"

typedef struct {
    unsigned char m; // Moyenne des pixels dans le bloc
    unsigned int e; // Erreur
    unsigned int u; // Uniformité
    int feuille;
    double variance;
} Node;

typedef struct {
    Node *nodes; 
    int size;
    int depth;
} Quadtree;

int get_parent_index(int node_index);
int is_fourth_child(int index);
Quadtree* build_quadtree(PGMImage* image);
void reconstruct_pixmap(Quadtree* tree, unsigned char* pixmap, int width, int nodeIndex, int startX, int startY, int size) ;
#endif