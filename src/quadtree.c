#include <stdlib.h>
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