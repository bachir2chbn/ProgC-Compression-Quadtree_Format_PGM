#include <stdlib.h>
#include <stdio.h>
#include "quadtree.h"




int get_parent_index(int node_index) {
    if (node_index == 0) {
        // Le nœud racine n'a pas de parent
        return -1; // Retourne -1 pour indiquer qu'il n'a pas de parent
    }
    return (node_index - 1) / 4; // Calcul de l'indice du parent
}

int is_fourth_child(int index) {
    // Un nœud est le 4ᵉ fils si son index modulo 4 est égal à 3
    return (index % 4 == 0);
}



unsigned char calculate_mean(unsigned char* pixmap, int x, int y, int size, int width) {
    int sum = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int index = (y + i) * width + (x + j);
            sum += pixmap[index];
        }
    }
    return (unsigned char)(sum / (size * size));
}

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


void draw_segmentation_grid(Quadtree* tree, unsigned char* pixmap, int width, int nodeIndex, int startX, int startY, int size) {
    Node* node = &tree->nodes[nodeIndex];

    // Si c'est une feuille uniforme, dessiner un cadre autour
    if (node->feuille && node->u) {
        for (int y = startY; y < startY + size; y++) {
            for (int x = startX; x < startX + size; x++) {
                // Bord haut
                if (y == startY) pixmap[y * width + x] = 255;
                // Bord bas
                if (y == startY + size - 1) pixmap[y * width + x] = 255;
                // Bord gauche
                if (x == startX) pixmap[y * width + x] = 255;
                // Bord droit
                if (x == startX + size - 1) pixmap[y * width + x] = 255;
            }
        }
        return;
    }

    // Si ce n'est pas une feuille, descendre dans les sous-blocs
    int halfSize = size / 2;
    int childIndex = 4 * nodeIndex + 1;

    for (int quadrant = 0; quadrant < 4; quadrant++) {
        int offsetX = (quadrant == 1 || quadrant == 2) ? halfSize : 0;
        int offsetY = (quadrant == 2 || quadrant == 3) ? halfSize : 0;

        draw_segmentation_grid(tree, pixmap, width, childIndex + quadrant, startX + offsetX, startY + offsetY, halfSize);
    }
}

Quadtree* build_quadtree(PGMImage* image, double alpha) {
    Quadtree * quadtree = malloc(sizeof(Quadtree));
    
    // Calculer le nombre total de nœuds

    quadtree->size = calculate_total_nodes(image->width);
    quadtree->depth = calculate_depth(image->width);
    printf("555\n");
    quadtree->nodes = (Node *)malloc(quadtree->size * sizeof(Node));
    if (!quadtree->nodes)
    {
        perror("Erreur d'allocation pour le quadtree");
        exit(EXIT_FAILURE);
    }
    quadtree->nodes = build_quadtree_suffix(quadtree, image->pixmap, 0, 0, image->width, image->width, 0);
    return quadtree;
}