#include <stdio.h>
#include "quadtree.h"
#include "decompression.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

// void build_quadtree_from_file(Quadtree* quadtree, int index, int parent_m, BitReader* reader) {
//     Node* node = &quadtree->nodes[index];

//     // Lire la moyenne si ce n'est pas le quatrième fils
//     if (index % 4 != 3) {
//         node->m = read_bits(reader, 8); // Moyenne sur 8 bits
//     } else {
//         // Calculer la moyenne pour le quatrième fils
//         int e = quadtree->nodes[(index - 3) / 4].e;
//         int m1 = quadtree->nodes[index - 3].m;
//         int m2 = quadtree->nodes[index - 2].m;
//         int m3 = quadtree->nodes[index - 1].m;
//         node->m = (4 * parent_m + e) - (m1 + m2 + m3);
//     }

//     // Si c'est une feuille
//     if (index >= pow(4, quadtree->depth)) {
//         node->feuille = 1;
//         return;
//     }

//     // Lire l'erreur et l'uniformité si nécessaire
//     node->e = read_bits(reader, 2); // Erreur sur 2 bits
//     if (node->e == 0) { // Si l'erreur est nulle, lire le bit d'uniformité
//         node->u = read_bits(reader, 1);
//         if (node->u == 1) {
//             // Si le bloc est uniforme, tous les fils héritent de la même valeur
//             for (int i = 0; i < 4; i++) {
//                 int child_index = 4 * index + 1 + i;
//                 quadtree->nodes[child_index].m = node->m;
//                 quadtree->nodes[child_index].feuille = 1;
//             }
//             return;
//         }
//     }

//     // Construire récursivement les fils
//     for (int i = 0; i < 4; i++) {
//         int child_index = 4 * index + 1 + i;
//         build_quadtree_from_file(quadtree, child_index, node->m, reader);
//     }
// }

// Quadtree* read_and_build_quadtree(const char* filename) {
//     FILE* file = fopen(filename, "rb");
//     if (!file) {
//         perror("Erreur lors de l'ouverture du fichier compressé");
//         return NULL;
//     }

//     // Vérifier que le fichier n'est pas vide
//     fseek(file, 0, SEEK_END);
//     long file_size = ftell(file);
//     rewind(file);

//     if (file_size <= 0) {
//         fprintf(stderr, "Erreur : le fichier est vide ou corrompu.\n");
//         fclose(file);
//         return NULL;
//     }
//     size_t len = 0;      // Taille allouée pour le buffer

//     // for (int i = 0; i < 3; i++) {
//     //     size_t read = fgets( &line,1,file); // Lire la ligne
//     //     if (read == -1) {
//     //         fprintf(stderr, "Erreur : impossible de lire la ligne %d\n", i + 1);
//     //         free(line);
//     //         fclose(file);
//     //         return NULL;
//     //     }
//     //     printf("Ligne %d : %s", i + 1, line); // Affiche la ligne
//     // }

//    // Lire le code d’identifications
//     char line[256]; // Buffer pour stocker chaque ligne
//     char magic[3]; // Buffer pour lire les deux premiers caractères et le caractère nul '\0'

//     // Lire les deux premiers caractères
//     if (fread(magic, 1, 2, file) != 2) {
//         fprintf(stderr, "Erreur : impossible de lire le code d'identification.\n");
//         fclose(file);
//         return NULL;
//     }
//     // Lire les 3 premières lignes
//     for (int i = 0; i < 1; i++) {
//         if (fgets(line, sizeof(line), file) == NULL) {
//             fprintf(stderr, "Erreur : impossible de lire la ligne %d.\n", i + 1);
//             fclose(file);
//             return NULL;
//         }
//         // Supprimer le saut de ligne, si présent
//         line[strcspn(line, "\n")] = '\0';
//         printf("Ligne %d : %s\n", i + 1, line);
//     }
    

//     //Lecture d'un octet supplémentaire
//     // char c = fgetc(file);
//     // if (c == EOF) {
//     //     fprintf(stderr, "Erreur : fichier trop court après le code d'identification.\n");
//     //     fclose(file);
//     //     return NULL;
//     // }

//     // Initialiser le lecteur de bits
//     BitReader reader = {0, 0, file};

//     // Lire la profondeur
//     int depth = read_bits(&reader, 8);
//     if (depth <= 0) {
//         fprintf(stderr, "Erreur : profondeur invalide.\n");
//         fclose(file);
//         return NULL;
//     }

//     // Initialiser le Quadtree
//     Quadtree* quadtree = (Quadtree*)malloc(sizeof(Quadtree));
//     if (!quadtree) {
//         perror("Erreur d'allocation pour le Quadtree");
//         fclose(file);
//         return NULL;
//     }

//     quadtree->depth = depth;
//     quadtree->size = (pow(4, depth + 1) - 1) / 3;
//     quadtree->nodes = (Node*)malloc(quadtree->size * sizeof(Node));
//     if (!quadtree->nodes) {
//         perror("Erreur d'allocation pour les nœuds du Quadtree");
//         fclose(file);
//         free(quadtree);
//         return NULL;
//     }

//     // Lire les données et construire le Quadtree
//     build_quadtree_from_file(quadtree, 0, 0, &reader);

//     fclose(file);
//     return quadtree;
// }


// Fonction pour lire l'en-tête d'un fichier QTC
int read_header(FILE* file, char* identifier, char* metadata) {
    // Lire l'identifiant
    if (fscanf(file, "%2s\n", identifier) != 1) {
        fprintf(stderr, "Erreur : Impossible de lire l'identifiant\n");
        return -1;
    }

    // Lire les métadonnées (date et taux de compression)
    if (fgets(metadata, 256, file) == NULL) {
        fprintf(stderr, "Erreur : Impossible de lire les métadonnées\n");
        return -1;
    }
    if (fgets(metadata, 256, file) == NULL) {
        fprintf(stderr, "Erreur : Impossible de lire les métadonnées\n");
        return -1;
    }


    return 0;
}



int is_leaf(int index, int total_nodes, int depth) {
    // Calculer l'indice de départ des feuilles
    int terminal_start_index = total_nodes - pow(4, depth);

    // Vérifier si l'index est dans la plage des feuilles
    return index >= terminal_start_index;
}


// Fonction pour lire les bits depuis un fichier
unsigned char read_bits(FILE* file, int bit_count, unsigned char* buffer, int* buffer_count) {
    unsigned char value = 0;
    for (int i = 0; i < bit_count; i++) {
        if (*buffer_count == 0) {
            *buffer = fgetc(file);
            *buffer_count = 8;
        }

        value = (value << 1) | ((*buffer >> (*buffer_count - 1)) & 1);
        (*buffer_count)--;
    }
    return value;
}

// // Fonction pour reconstruire un quadtree à partir d'un fichier compressé
// Quadtree* decode_quadtree(const char* filename) {
//     FILE* file = fopen(filename, "rb");
//     if (!file) {
//         perror("Erreur lors de l'ouverture du fichier compressé");
//         return NULL;
//     }

//     // Lire l'en-tête
//     char identifier[3];
//     char metadata[256];
//     int depth;
//     if (read_header(file, identifier, metadata) != 0) {
//         fclose(file);
//         return NULL;
//     }
    
//     // Variables pour la gestion des bits
//     unsigned char bit_buffer = 0;
//     int buffer_count = 0;

//     depth = read_bits(file,8,&bit_buffer, &buffer_count);
//     printf("l3omq = %d\n",depth);
//     // bit_buffer = 0;
//     // buffer_count = 0;
//     // unsigned int racine = read_bits(file,8,&bit_buffer, &buffer_count)  ;
//     // printf("aqarqooor = %d\n",racine);
//     // Initialiser le quadtree
//     Quadtree* quadtree = malloc(sizeof(Quadtree));
//     quadtree->depth = depth;
//     // quadtree->size = (1 << (2 * depth)) - 1; // Nombre total de nœuds
//     quadtree->size = (pow(4, depth + 1) - 1) / 3;
//     printf("le nombre tot de no= %d\n",quadtree->size);
//     quadtree->nodes = malloc(quadtree->size * sizeof(Node));

    
//     // Reconstruction des nœuds
//     for (int i = 0; i < quadtree->size; i++) {
//         Node* node = &quadtree->nodes[i];

//         // Lire la moyenne (8 bits)

//         if (i==0 || !is_fourth_child(i)){
//             node->m = read_bits(file, 8, &bit_buffer, &buffer_count);
//         }
        
        
//         if (i>4) printf("aq777arqooor = %d\n",node->m);
//         // printf("aqarqooor = %d\n",node->m);
//         // Si le nœud est une feuille, rien d'autre à lire
//         if (i>4) {
//             printf("je suis feuillle i = %d \n",i);
//             node->feuille = 1;
//             node->e = 0;
//             node->u = 1;
//             // continue;
//             if (quadtree->nodes[get_parent_index(i)].u ==1 ) {
//                 for (int j = 0; j < 4; j++) {
//                     int child_index = 4 * i + 1 + j; // Indices des fils
//                     node->m = quadtree->nodes[get_parent_index(i)].m;
//                     node->u = 1 ;
//                     node->e = 0;
//                     quadtree->nodes[child_index].feuille = is_leaf(j,quadtree->size,depth);
//                     printf("al3aaaaaaaaaaar = %d\n",node->m);
//                 }
//                 continue; // Passer au nœud suivant
//             }
//             if (i > 0 && is_fourth_child(i)) {
//                 int parent_index = get_parent_index(i);
//                 unsigned char m1 = quadtree->nodes[i - 3].m;
//                 unsigned char m2 = quadtree->nodes[i - 2].m;
//                 unsigned char m3 = quadtree->nodes[i - 1].m;
//                 node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e ) - (m1 + m2 + m3);
                
//             }
//             continue;
//         }
        
//             // Lire l'erreur (2 bits) et l'uniformité (1 bit)
//             printf("awww i =  %d\n", i);
//             if(!is_leaf(i,quadtree->size,depth)){
//                 node->e = read_bits(file, 2, &bit_buffer, &buffer_count);
//                 if(node->e ==0 ){
//                     node->u = read_bits(file, 1, &bit_buffer, &buffer_count);
//                 }
//                 node->feuille = 0;
//             }
//         // printf("zzzzzzzzz e compressed = %d\n", node->e);

//         // Interpoler le quatrième fils si nécessaire
//         if (i > 0 && is_fourth_child(i)) {
//             int parent_index = get_parent_index(i);
//             unsigned char m1 = quadtree->nodes[i - 3].m;
//             unsigned char m2 = quadtree->nodes[i - 2].m;
//             unsigned char m3 = quadtree->nodes[i - 1].m;
//             node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e ) - (m1 + m2 + m3);
//             continue;
//         }
//         // Si le nœud est uniforme, remplir directement ses fils
//         if (quadtree->nodes[get_parent_index(i)].u ==1 ) {
//             for (int j = 0; j < 4; j++) {
//                 int child_index = 4 * i + 1 + j; // Indices des fils
//                 node->m = quadtree->nodes[get_parent_index(i)].m;
//                 node->u = 1 ;
//                 node->e = 0;
//                 quadtree->nodes[child_index].feuille = is_leaf(j,quadtree->size,depth);
//                 printf("al3aaaaaaaaaaar = %d\n",node->m);
//             }
//             continue; // Passer au nœud suivant
//         }

        
//     }

//     fclose(file);
//     return quadtree;
// }

////////////////////////////////////////////////////////////////////////////////
// Quadtree* decode_quadtree(const char* filename) {
//     FILE* file = fopen(filename, "rb");
//     if (!file) {
//         perror("Erreur lors de l'ouverture du fichier compressé");
//         return NULL;
//     }

//     // Lire l'en-tête
//     char identifier[3];
//     char metadata[256];
//     int depth;
//     if (read_header(file, identifier, metadata) != 0) {
//         fclose(file);
//         return NULL;
//     }

//     // Variables pour la gestion des bits
//     unsigned char bit_buffer = 0;
//     int buffer_count = 0;

//     depth = read_bits(file, 8, &bit_buffer, &buffer_count);
//     printf("Profondeur = %d\n", depth);

//     // Initialiser le quadtree
//     Quadtree* quadtree = malloc(sizeof(Quadtree));
//     quadtree->depth = depth;
//     quadtree->size = (pow(4, depth + 1) - 1) / 3;
//     printf("Nombre total de nœuds = %d\n", quadtree->size);
//     quadtree->nodes = malloc(quadtree->size * sizeof(Node));

//     // Reconstruction des nœuds
//     for (int i = 0; i < quadtree->size; i++) {
//         Node* node = &quadtree->nodes[i];

//         // Lire la moyenne (8 bits)
//         if (!quadtree->nodes[get_parent_index(i)].u == 1 && (i == 0 || !is_fourth_child(i))) {
//             node->m = read_bits(file, 8, &bit_buffer, &buffer_count);
//         }



//         // Si le nœud est une feuille
//         if (is_leaf(i,quadtree->size,depth)) {
//             node->feuille = 1;
//             node->e = 0;
//             node->u = 1;

//             if (i > 0 && is_fourth_child(i)) {
//                 int parent_index = get_parent_index(i);
//                 unsigned char m1 = quadtree->nodes[i - 3].m;
//                 unsigned char m2 = quadtree->nodes[i - 2].m;
//                 unsigned char m3 = quadtree->nodes[i - 1].m;
//                 node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
//                 // continue;
//             }
            

//             if (quadtree->nodes[get_parent_index(i)].u == 1) {
//                 // for (int j = 0; j < 4; j++) {
//                 //     int child_index = 4 * i + 1 + j;
//                 node->m = quadtree->nodes[get_parent_index(i)].m;
//                 node->u = 1;
//                 node->e = 0;
//                     // quadtree->nodes[i].feuille = is_leaf(j, quadtree->size, depth);
//                     printf("Valeur uniforme assignée = %d\n", node->m);
//                 // }
//                 // continue;
//             }

//            continue; 
//         }

//         // Lire l'erreur (2 bits) et l'uniformité (1 bit)
//         if (!is_leaf(i, quadtree->size, depth)) {
//             printf("Lecture des données du nœud, index = %d\n", i);
//             node->e = read_bits(file, 2, &bit_buffer, &buffer_count);
//             if (node->e == 0) {
//                 node->u = read_bits(file, 1, &bit_buffer, &buffer_count);
//             }
//             // node->feuille = 0;
//         }

//         // Interpoler le quatrième fils si nécessaire
//         if (i > 0 && is_fourth_child(i)) {
//             int parent_index = get_parent_index(i);
//             unsigned char m1 = quadtree->nodes[i - 3].m;
//             unsigned char m2 = quadtree->nodes[i - 2].m;
//             unsigned char m3 = quadtree->nodes[i - 1].m;
//             node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
//             continue;
//         }

//         // Si le nœud est uniforme, remplir directement ses fils
//         if (quadtree->nodes[get_parent_index(i)].u == 1) {
//             // for (int j = 0; j < 4; j++) {
//             //     int child_index = 4 * i + 1 + j;
//                 node->m = quadtree->nodes[get_parent_index(i)].m;
//                 node->u = 1;
//                 node->e = 0;
//                 // quadtree->nodes[child_index].feuille = is_leaf(j, quadtree->size, depth);
//                 printf("Valeur uniforme assignée = %d\n", node->m);
//             // }

//         }
//     }

//     fclose(file);
//     return quadtree;
// }

////////////////////////////////////////////////////////////////////////////////////////////

// Quadtree* decode_quadtree(const char* filename) {
//     FILE* file = fopen(filename, "rb");
//     if (!file) {
//         perror("Erreur lors de l'ouverture du fichier compressé");
//         return NULL;
//     }

//     // Lire l'en-tête
//     char identifier[3];
//     char metadata[256];
//     int depth;
//     if (read_header(file, identifier, metadata) != 0) {
//         fclose(file);
//         return NULL;
//     }

//     // Variables pour la gestion des bits
//     unsigned char bit_buffer = 0;
//     int buffer_count = 0;

//     depth = read_bits(file, 8, &bit_buffer, &buffer_count);
//     printf("Profondeur = %d\n", depth);

//     // Initialiser le quadtree
//     Quadtree* quadtree = malloc(sizeof(Quadtree));
//     quadtree->depth = depth;
//     quadtree->size = (pow(4, depth + 1) - 1) / 3;
//     printf("Nombre total de nœuds = %d\n", quadtree->size);
//     quadtree->nodes = malloc(quadtree->size * sizeof(Node));

//     rebuild_quadtree(quadtree, file, &bit_buffer, &buffer_count);

//     fclose(file);
//     return quadtree;
// }

// void rebuild_quadtree(Quadtree* quadtree, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
//     for (int i = 0; i < quadtree->size; i++) {
//         Node* node = &quadtree->nodes[i];

//         // Lire la moyenne (8 bits)
//         if (!quadtree->nodes[get_parent_index(i)].u == 1 && (i == 0 || !is_fourth_child(i))) {
//             node->m = read_bits(file, 8, bit_buffer, buffer_count);
//         }

//         // Si le nœud est une feuille
//         if (is_leaf(i, quadtree->size, quadtree->depth)) {
//             node->feuille = 1;
//             node->e = 0;
//             node->u = 1;

//             if (i > 0 && is_fourth_child(i)) {
//                 int parent_index = get_parent_index(i);
//                 unsigned char m1 = quadtree->nodes[i - 3].m;
//                 unsigned char m2 = quadtree->nodes[i - 2].m;
//                 unsigned char m3 = quadtree->nodes[i - 1].m;
//                 node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
//             }

//             if (quadtree->nodes[get_parent_index(i)].u == 1) {
//                 node->m = quadtree->nodes[get_parent_index(i)].m;
//                 node->u = 1;
//                 node->e = 0;
//                 printf("Valeur uniforme assignée = %d\n", node->m);
//             }

//             continue;
//         }

//         // Lire l'erreur (2 bits) et l'uniformité (1 bit)
//         if (!is_leaf(i, quadtree->size, quadtree->depth)) {
//             printf("Lecture des données du nœud, index = %d\n", i);
//             node->e = read_bits(file, 2, bit_buffer, buffer_count);
//             if (node->e == 0) {
//                 node->u = read_bits(file, 1, bit_buffer, buffer_count);
//             }
//         }

//         // Interpoler le quatrième fils si nécessaire
//         if (i > 0 && is_fourth_child(i)) {
//             int parent_index = get_parent_index(i);
//             unsigned char m1 = quadtree->nodes[i - 3].m;
//             unsigned char m2 = quadtree->nodes[i - 2].m;
//             unsigned char m3 = quadtree->nodes[i - 1].m;
//             node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
//             continue;
//         }

//         // Si le nœud est uniforme, remplir directement ses fils
//         if (quadtree->nodes[get_parent_index(i)].u == 1) {
//             node->m = quadtree->nodes[get_parent_index(i)].m;
//             node->u = 1;
//             node->e = 0;
//             printf("Valeur uniforme assignée = %d\n", node->m);
//         }
//     }
// }


Quadtree* decode_quadtree(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier compressé");
        return NULL;
    }

    // Lire l'en-tête
    char identifier[3];
    char metadata[256];
    int depth;
    if (read_header(file, identifier, metadata) != 0) {
        fclose(file);
        return NULL;
    }

    // Variables pour la gestion des bits
    unsigned char bit_buffer = 0;
    int buffer_count = 0;

    depth = read_bits(file, 8, &bit_buffer, &buffer_count);
    printf("Profondeur = %d\n", depth);

    // Initialiser le quadtree
    Quadtree* quadtree = malloc(sizeof(Quadtree));
    quadtree->depth = depth;
    quadtree->size = (pow(4, depth + 1) - 1) / 3;
    printf("Nombre total de nœuds = %d\n", quadtree->size);
    quadtree->nodes = malloc(quadtree->size * sizeof(Node));

    rebuild_quadtree(quadtree, file, &bit_buffer, &buffer_count);

    fclose(file);
    return quadtree;
}

void rebuild_quadtree(Quadtree* quadtree, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
    for (int i = 0; i < quadtree->size; i++) {
        Node* node = &quadtree->nodes[i];

        // Gestion de la lecture de la moyenne
        if (!quadtree->nodes[get_parent_index(i)].u == 1 && (i == 0 || !is_fourth_child(i))) {
            node->m = read_bits(file, 8, bit_buffer, buffer_count);
        }

        // Gestion des feuilles
        if (is_leaf(i, quadtree->size, quadtree->depth)) {
            handle_leaf_node(quadtree, node, i, file, bit_buffer, buffer_count);
            continue;
        }

        // Lecture des propriétés du nœud
        if (!is_leaf(i, quadtree->size, quadtree->depth)) {
            handle_non_leaf_node(file, node, bit_buffer, buffer_count, i);
        }

        // Interpolation pour le quatrième fils
        if (i > 0 && is_fourth_child(i)) {
            interpolate_fourth_child(quadtree, node, i);
            continue;
        }

        // Gestion des blocs uniformes
        if (quadtree->nodes[get_parent_index(i)].u == 1) {
            handle_uniform_block(quadtree, node, i);
        }
    }
}

void handle_leaf_node(Quadtree* quadtree, Node* node, int index, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
    node->feuille = 1;
    node->e = 0;
    node->u = 1;

    if (index > 0 && is_fourth_child(index)) {
        int parent_index = get_parent_index(index);
        unsigned char m1 = quadtree->nodes[index - 3].m;
        unsigned char m2 = quadtree->nodes[index - 2].m;
        unsigned char m3 = quadtree->nodes[index - 1].m;
        node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
    }

    if (quadtree->nodes[get_parent_index(index)].u == 1) {
        node->m = quadtree->nodes[get_parent_index(index)].m;
        node->u = 1;
        node->e = 0;
        printf("Valeur uniforme assignée = %d\n", node->m);
    }
}

void handle_non_leaf_node(FILE* file, Node* node, unsigned char* bit_buffer, int* buffer_count, int index) {
    printf("Lecture des données du nœud, index = %d\n", index);
    node->e = read_bits(file, 2, bit_buffer, buffer_count);
    if (node->e == 0) {
        node->u = read_bits(file, 1, bit_buffer, buffer_count);
    }
}

void interpolate_fourth_child(Quadtree* quadtree, Node* node, int index) {
    int parent_index = get_parent_index(index);
    unsigned char m1 = quadtree->nodes[index - 3].m;
    unsigned char m2 = quadtree->nodes[index - 2].m;
    unsigned char m3 = quadtree->nodes[index - 1].m;
    node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
}

void handle_uniform_block(Quadtree* quadtree, Node* node, int index) {
    node->m = quadtree->nodes[get_parent_index(index)].m;
    node->u = 1;
    node->e = 0;
    printf("Valeur uniforme assignée = %d\n", node->m);
}
