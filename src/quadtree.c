/**
 * @file quadtree.c
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Implementation des fonctions de construction et manipulation du Quadtree.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier implemente les fonctions de construction du quadtree a partir
 * d'une image PGM (parcours suffixe), de reconstruction de l'image a partir
 * du quadtree, ainsi que les fonctions utilitaires (parent, quatrieme fils, moyenne).
 */

#include <stdlib.h>
#include <stdio.h>
#include "quadtree.h"


/**
 * @brief Calcule l'indice du parent d'un nœud dans un quadtree.
 *
 * Cette fonction retourne l'indice du parent d'un nœud donné dans un tableau
 * représentant un quadtree.
 *
 * @param node_index Indice du nœud courant.
 * @return int L'indice du parent ou -1 si le nœud est la racine.
 */
int get_parent_index(int node_index) {
    if (node_index == 0) {
        // Le nœud racine n'a pas de parent
        return -1; // Retourne -1 pour indiquer qu'il n'a pas de parent
    }
    return (node_index - 1) / 4; // Calcul de l'indice du parent
}

/**
 * @brief Vérifie si un nœud est le quatrième fils dans un quadtree.
 *
 * Cette fonction détermine si un nœud est le quatrième fils en utilisant
 * son indice modulo 4.
 *
 * @param index Indice du nœud à vérifier.
 * @return int Retourne 1 si le nœud est le quatrième fils, 0 sinon.
 */
int is_fourth_child(int index) {
    // Un nœud est le 4ᵉ fils si son index modulo 4 est égal à 3
    return (index % 4 == 0);
}



/**
 * @brief Calcule la moyenne des valeurs de pixels dans un bloc d'image.
 *
 * Cette fonction calcule la moyenne des pixels dans un bloc rectangulaire
 * de dimensions spécifiées.
 *
 * @param pixmap Tableau de pixels représentant l'image.
 * @param x Coordonnée X de l'origine du bloc.
 * @param y Coordonnée Y de l'origine du bloc.
 * @param size Taille du bloc (largeur et hauteur).
 * @param width Largeur de l'image en pixels.
 * @return unsigned char La moyenne des valeurs de pixels dans le bloc.
 */
static unsigned char calculate_mean(unsigned char* pixmap, int x, int y, int size, int width) {
    int sum = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int index = (y + i) * width + (x + j);
            sum += pixmap[index];
        }
    }
    return (unsigned char)(sum / (size * size));
}



/**
 * @brief Construit un quadtree en utilisant un parcours suffixe (postfixe).
 *
 * Cette fonction initialise les nœuds d'un quadtree en parcourant les blocs
 * d'une image dans un ordre suffixe. Elle divise récursivement l'image en
 * sous-blocs et calcule les propriétés des nœuds.
 *
 * @param quadtree Pointeur vers la structure du quadtree.
 * @param pixmap Tableau de pixels représentant l'image.
 * @param x Coordonnée X de l'origine du bloc courant.
 * @param y Coordonnée Y de l'origine du bloc courant.
 * @param size Taille du bloc courant (largeur et hauteur).
 * @param width Largeur de l'image en pixels.
 * @param index Indice du nœud courant dans le quadtree.
 * @return Node* Pointeur vers le nœud courant.
 */
Node* build_quadtree_suffix(Quadtree *quadtree, unsigned char* pixmap, int x, int y, int size, int width, int index) {
    Node* node = &quadtree->nodes[index]; // Référence au nœud courant

    // Si la taille est 1, c'est une feuille
    if (size == 1) {
        node->m = calculate_mean(pixmap, x, y, size, width); // Moyenne
        node->u = 1; // Uniforme
        node->e = 0; // Pas d'erreur
        node->feuille = 1;
        return node;
    }
    // Indices des fils
    int half = size / 2;
    int child1 = 4 * index + 1; // Haut gauche
    int child2 = 4 * index + 2; // Haut droit
    int child3 = 4 * index + 4; // Bas droit
    int child4 = 4 * index + 3; // Bas gauche
    // 1. Descendre d'abord dans les sous-blocs (suffixe)
    build_quadtree_suffix(quadtree, pixmap, x, y, half, width, child1);
    build_quadtree_suffix(quadtree, pixmap, x + half, y, half, width, child2);
    build_quadtree_suffix(quadtree, pixmap, x, y + half, half, width, child3);
    build_quadtree_suffix(quadtree, pixmap, x + half, y + half, half, width, child4);
    // 2. Traiter le nœud courant après les fils
    // Récupérer les moyennes des fils
    unsigned char m1 = quadtree->nodes[child1].m;
    unsigned char m2 = quadtree->nodes[child2].m;
    unsigned char m3 = quadtree->nodes[child3].m;
    unsigned char m4 = quadtree->nodes[child4].m;
    // Calculer la moyenne du nœud courant
    node->m = (m1 + m2 + m3 + m4) / 4;
    // Vérifier si le bloc est uniforme
    if (quadtree->nodes[child1].u == 1 && quadtree->nodes[child2].u == 1 &&
        quadtree->nodes[child3].u == 1 && quadtree->nodes[child4].u == 1 &&
        m1 == m2 && m2 == m3 && m3 == m4) {
        node->u = 1; // Uniforme
        node->e = 0; // Pas d'erreur
    } else {
        node->u = 0; // Non uniforme
        // Calculer l'erreur (modulo 4)
        int s = m1 + m2 + m3 + m4;
        node->e = s % 4;
    }
    node->feuille = 0; // Ce nœud n'est pas une feuille
    return node;
}



/**
 * @brief Reconstruit une image à partir d'un quadtree.
 *
 * Cette fonction remplit un tableau de pixels (pixmap) en parcourant
 * récursivement un quadtree. Les valeurs des feuilles sont copiées
 * dans le tableau aux emplacements correspondants.
 *
 * @param tree Pointeur vers la structure du quadtree.
 * @param pixmap Tableau de pixels à remplir.
 * @param width Largeur de l'image en pixels.
 * @param nodeIndex Indice du nœud courant dans le quadtree.
 * @param startX Coordonnée X du coin supérieur gauche du bloc courant.
 * @param startY Coordonnée Y du coin supérieur gauche du bloc courant.
 * @param size Taille du bloc courant (largeur et hauteur).
 */
void reconstruct_pixmap(Quadtree* tree, unsigned char* pixmap, int width, int nodeIndex, int startX, int startY, int size) {
    Node* node = &tree->nodes[nodeIndex];
    // Si c'est une feuille, remplir chaque pixel dans le bloc correspondant
    if (node->feuille) {
        for (int y = startY; y < startY + size; y++) {
            for (int x = startX; x < startX + size; x++) {
                // printf("nodem = %d\n",node->m);
                pixmap[y * width + x] = node->m;
                // printf("nodem = %d\n",node->m);
            }
        }
        return;
    }

    // Si ce n'est pas une feuille, diviser en sous-blocs
    int halfSize = size / 2;
    int childIndex = 4 * nodeIndex + 1;

    // Parcourir les 4 quadrants avec boucles
    for (int quadrant = 0; quadrant < 4; quadrant++) {
        int offsetX = (quadrant == 1 || quadrant == 2) ? halfSize : 0;
        int offsetY = (quadrant == 2 || quadrant == 3) ? halfSize : 0;

        reconstruct_pixmap(tree, pixmap, width, childIndex + quadrant, startX + offsetX, startY + offsetY, halfSize);
    }
}




/**
 * @brief Construit un quadtree à partir d'une image PGM.
 *
 * Cette fonction alloue la mémoire nécessaire pour un quadtree, initialise
 * ses propriétés (taille, profondeur) et remplit ses nœuds en utilisant
 * un parcours suffixe sur l'image.
 *
 * @param image Pointeur vers la structure PGMImage contenant l'image.
 * @return Quadtree* Pointeur vers le quadtree construit ou NULL en cas d'erreur.
 *
 * @note La mémoire allouée pour le quadtree va être libérée après utilisation.
 */
Quadtree* build_quadtree(PGMImage* image) {
    // Vérification des paramètres
    if (!image || image->width <= 0 || image->height <= 0 || !image->pixmap) {
        fprintf(stderr, "Erreur : Paramètres invalides pour build_quadtree\n");
        return NULL;
    }
    // Allocation de mémoire pour le quadtree
    Quadtree * quadtree = malloc(sizeof(Quadtree));
    if(!quadtree){
        perror("Erreur d'allocation pour le quadtree");
        return NULL;
    }
    
    // Calculer la taille totale des nœuds et la profondeur
    quadtree->size = calculate_total_nodes(image->width);
    quadtree->depth = calculate_depth(image->width);
    
    // Allocation de mémoire pour les nœuds
    quadtree->nodes = (Node *)malloc(quadtree->size * sizeof(Node));
    if (!quadtree->nodes)
    {
        perror("Erreur d'allocation pour les noeuds");
        return NULL;
    }
    quadtree->nodes = build_quadtree_suffix(quadtree, image->pixmap, 0, 0, image->width, image->width, 0);
    return quadtree;
}