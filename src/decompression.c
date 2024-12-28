#include <stdio.h>
#include "quadtree.h"
#include "decompression.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

void build_quadtree_from_file(Quadtree* quadtree, int index, int parent_m, BitReader* reader) {
    Node* node = &quadtree->nodes[index];

    // Lire la moyenne si ce n'est pas le quatrième fils
    if (index % 4 != 3) {
        node->m = read_bits(reader, 8); // Moyenne sur 8 bits
    } else {
        // Calculer la moyenne pour le quatrième fils
        int e = quadtree->nodes[(index - 3) / 4].e;
        int m1 = quadtree->nodes[index - 3].m;
        int m2 = quadtree->nodes[index - 2].m;
        int m3 = quadtree->nodes[index - 1].m;
        node->m = (4 * parent_m + e) - (m1 + m2 + m3);
    }

    // Si c'est une feuille
    if (index >= pow(4, quadtree->depth)) {
        node->feuille = 1;
        return;
    }

    // Lire l'erreur et l'uniformité si nécessaire
    node->e = read_bits(reader, 2); // Erreur sur 2 bits
    if (node->e == 0) { // Si l'erreur est nulle, lire le bit d'uniformité
        node->u = read_bits(reader, 1);
        if (node->u == 1) {
            // Si le bloc est uniforme, tous les fils héritent de la même valeur
            for (int i = 0; i < 4; i++) {
                int child_index = 4 * index + 1 + i;
                quadtree->nodes[child_index].m = node->m;
                quadtree->nodes[child_index].feuille = 1;
            }
            return;
        }
    }

    // Construire récursivement les fils
    for (int i = 0; i < 4; i++) {
        int child_index = 4 * index + 1 + i;
        build_quadtree_from_file(quadtree, child_index, node->m, reader);
    }
}

Quadtree* read_and_build_quadtree(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier compressé");
        return NULL;
    }

    // Vérifier que le fichier n'est pas vide
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size <= 0) {
        fprintf(stderr, "Erreur : le fichier est vide ou corrompu.\n");
        fclose(file);
        return NULL;
    }
    size_t len = 0;      // Taille allouée pour le buffer

    // for (int i = 0; i < 3; i++) {
    //     size_t read = fgets( &line,1,file); // Lire la ligne
    //     if (read == -1) {
    //         fprintf(stderr, "Erreur : impossible de lire la ligne %d\n", i + 1);
    //         free(line);
    //         fclose(file);
    //         return NULL;
    //     }
    //     printf("Ligne %d : %s", i + 1, line); // Affiche la ligne
    // }

   // Lire le code d’identifications
    char line[256]; // Buffer pour stocker chaque ligne
    char magic[3]; // Buffer pour lire les deux premiers caractères et le caractère nul '\0'

    // Lire les deux premiers caractères
    if (fread(magic, 1, 2, file) != 2) {
        fprintf(stderr, "Erreur : impossible de lire le code d'identification.\n");
        fclose(file);
        return NULL;
    }
    // Lire les 3 premières lignes
    for (int i = 0; i < 1; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            fprintf(stderr, "Erreur : impossible de lire la ligne %d.\n", i + 1);
            fclose(file);
            return NULL;
        }
        // Supprimer le saut de ligne, si présent
        line[strcspn(line, "\n")] = '\0';
        printf("Ligne %d : %s\n", i + 1, line);
    }
    

    //Lecture d'un octet supplémentaire
    // char c = fgetc(file);
    // if (c == EOF) {
    //     fprintf(stderr, "Erreur : fichier trop court après le code d'identification.\n");
    //     fclose(file);
    //     return NULL;
    // }

    // Initialiser le lecteur de bits
    BitReader reader = {0, 0, file};

    // Lire la profondeur
    int depth = read_bits(&reader, 8);
    if (depth <= 0) {
        fprintf(stderr, "Erreur : profondeur invalide.\n");
        fclose(file);
        return NULL;
    }

    // Initialiser le Quadtree
    Quadtree* quadtree = (Quadtree*)malloc(sizeof(Quadtree));
    if (!quadtree) {
        perror("Erreur d'allocation pour le Quadtree");
        fclose(file);
        return NULL;
    }

    quadtree->depth = depth;
    quadtree->size = (pow(4, depth + 1) - 1) / 3;
    quadtree->nodes = (Node*)malloc(quadtree->size * sizeof(Node));
    if (!quadtree->nodes) {
        perror("Erreur d'allocation pour les nœuds du Quadtree");
        fclose(file);
        free(quadtree);
        return NULL;
    }

    // Lire les données et construire le Quadtree
    build_quadtree_from_file(quadtree, 0, 0, &reader);

    fclose(file);
    return quadtree;
}


