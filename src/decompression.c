#include <stdio.h>
#include "quadtree.h"
#include "decompression.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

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



Quadtree* decode_qtc(const char* filename) {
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
    //lire la profendeur 
    depth = read_bits(file, 8, &bit_buffer, &buffer_count);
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

// void rebuild_quadtree(Quadtree* quadtree, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
//     for (int i = 0; i < quadtree->size; i++) {
//         Node* node = &quadtree->nodes[i];
         
//         // Gestion des blocs uniformes
//         if ( i > 0 && quadtree->nodes[get_parent_index(i)].u == 1) {
//             // printf("u = %d\n",quadtree->nodes[get_parent_index(i)].u);
//             handle_uniform_block(quadtree, node, i);
//             continue;
//         }
//         // printf("il est la i = %d\n",i);
//         // Gestion des feuilles
//         if ( is_leaf(i, quadtree->size, quadtree->depth)) { //le cas des feuilles
            
//             handle_leaf_node(quadtree, node, i, file, bit_buffer, buffer_count);
            
//         }
//         else{               //le cas des noeuds interne
                
//                 if (i ==0 || ! is_fourth_child(i)) {
                    
//                 node->m = read_bits(file, 8, bit_buffer, buffer_count);               
//                 }
//                 else{
//                     interpolate_fourth_child(quadtree, node, i);
//                 }
            
//             node->e = read_bits(file, 2, bit_buffer, buffer_count);               
//             if (node->e == 0) {
//             node->u = read_bits(file, 1, bit_buffer, buffer_count);
//             }
//             else{
//                 node->u = 0;
//             }
//         }
//         // // Gestion de la lecture de la moyenne
//         // if (!quadtree->nodes[get_parent_index(i)].u == 1 && (i == 0 || !is_fourth_child(i))) {
//         //     node->m = read_bits(file, 8, bit_buffer, buffer_count);
           
//         // }
//         // printf("alooo %d\n",node->m);
        

//         // // Lecture des propriétés du nœud
//         // if (!is_leaf(i, quadtree->size, quadtree->depth)) {
//         //     handle_non_leaf_node(file, node, bit_buffer, buffer_count, i);
//         // }

//         // // Interpolation pour le quatrième fils
//         // if (i > 0 && is_fourth_child(i)) {
//         //     interpolate_fourth_child(quadtree, node, i);
//         //     continue;
//         // }

        
//     }
    

       
// }

void rebuild_quadtree(Quadtree* quadtree, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
    if (!quadtree || !file || !bit_buffer || !buffer_count) {
        fprintf(stderr, "Erreur : Paramètres invalides pour rebuild_quadtree\n");
        return;
    }

    for (int nodeIndex = 0; nodeIndex < quadtree->size; nodeIndex++) {
        Node* node = &quadtree->nodes[nodeIndex];
        // printf("il est la i = %d\n",nodeIndex);

        // Vérifie l'accès au parent
        Node* parent = (nodeIndex == 0) ? NULL : &quadtree->nodes[get_parent_index(nodeIndex)];
        if (nodeIndex != 0 && parent == NULL) {
            fprintf(stderr, "Erreur : Parent introuvable pour le nœud %d\n", nodeIndex);
            continue;
        }

        // Si le parent est uniforme
        if (parent && parent->u == 1) {
            node->m = parent->m;
            node->e = 0;
            node->u = 1;
            if (is_leaf(nodeIndex,quadtree->size,quadtree->depth)){
                node->feuille=1;
            }
            else{
                node->feuille=0;
            }
            continue;
        }

        // Si le nœud est une feuille
        if (is_leaf(nodeIndex, quadtree->size, quadtree->depth)) {
            
            if (!is_fourth_child(nodeIndex)) {
                node->m = read_bits(file, 8, bit_buffer, buffer_count);
                
            } else {
                if (nodeIndex < 3) {
                    fprintf(stderr, "Erreur : Indices invalides pour interpoler m4 au nœud %d\n", nodeIndex);
                    continue;
                }
                Node* firstChild = &quadtree->nodes[nodeIndex - 3];
                Node* secondChild = &quadtree->nodes[nodeIndex - 2];
                Node* thirdChild = &quadtree->nodes[nodeIndex - 1];

                node->m = (4 * parent->m + parent->e) -
                          (firstChild->m + secondChild->m + thirdChild->m);
            }
            node->e = 0;
            node->u = 1; // Les feuilles sont toujours uniformes
            node->feuille=1;
            continue;
        }

        // Si le nœud est interne
        node->feuille=0;
        if (nodeIndex== 0 || !is_fourth_child(nodeIndex)) {
            // printf("i = %d\n",nodeIndex);
            node->m = read_bits(file, 8, bit_buffer, buffer_count);
        } else {
            // if (nodeIndex < 3) {
            //     fprintf(stderr, "Erreur : Indices invalides pour interpoler m4 au nœud interne %d\n", nodeIndex);
            //     continue;
            // }
            Node* firstChild = &quadtree->nodes[nodeIndex - 3];
            Node* secondChild = &quadtree->nodes[nodeIndex - 2];
            Node* thirdChild = &quadtree->nodes[nodeIndex - 1];

            node->m = (4 * parent->m + parent->e) -
                      (firstChild->m + secondChild->m + thirdChild->m);
        }

        // Lire epsilon
        node->e = read_bits(file, 2, bit_buffer, buffer_count);

        // Lire uniform si epsilon == 0
        if (node->e == 0) {
            node->u = read_bits(file, 1, bit_buffer, buffer_count);
        } else {
            node->u = 0;
        }
    }
}




void handle_leaf_node(Quadtree* quadtree, Node* node, int index, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
    if(!is_fourth_child(index)){
        node->m = read_bits(file, 8, bit_buffer, buffer_count);
    }
    else{
        interpolate_fourth_child(quadtree, node, index);
    }
    node->feuille = 1;
    node->e = 0;
    node->u = 1;


    // if (index > 0 && is_fourth_child(index)) {
    //     int parent_index = get_parent_index(index);
    //     unsigned char m1 = quadtree->nodes[index - 3].m;
    //     unsigned char m2 = quadtree->nodes[index - 2].m;
    //     unsigned char m3 = quadtree->nodes[index - 1].m;
    //     node->m = (4 * quadtree->nodes[parent_index].m + quadtree->nodes[parent_index].e) - (m1 + m2 + m3);
    // }
    // if (quadtree->nodes[get_parent_index(index)].u == 1 && quadtree->nodes[get_parent_index(index)].e ==0 ) {
    //     node->m = quadtree->nodes[get_parent_index(index)].m;
    //     node->u = 1;
    //     node->e = 0;
    //     // printf("Valeur uniforme assignée = %d\n", node->m);
    // }
}

void handle_non_leaf_node(FILE* file, Node* node, unsigned char* bit_buffer, int* buffer_count, int index) {
    // printf("Lecture des données du nœud, index = %d\n", index);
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
    
    // printf("Valeur uniforme assignée = %d\n", node->m);
}


void decode_qtc_to_pgm(const char* input_file, const char* output_file, int display_grid){
    Quadtree *quadtree = decode_qtc(input_file);
    PGMImage * image;
    int taille_image = pow(2,quadtree->depth);
    unsigned char* pixmap = (unsigned char*)malloc(taille_image * taille_image);
    reconstruct_pixmap(quadtree, pixmap, taille_image, 0, 0, 0, taille_image);    
    write_pgm_binary("Mypeng.512.pgm", pixmap, taille_image, taille_image);
    if (display_grid){
        printf("alllla7\n");
    }
    free(pixmap);
    free(quadtree);

}

