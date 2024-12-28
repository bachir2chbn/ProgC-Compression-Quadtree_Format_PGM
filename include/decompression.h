#ifndef DECOMPRESSION_H
#define DECOMPRESSION_H
#include <stdio.h>
#include "quadtree.h"
#include "file_utile.h"

// // Fonction utilitaire pour lire des bits
// typedef struct {
//     unsigned char bit_buffer;
//     int buffer_count;
// } BitReader;
void build_quadtree_from_file(Quadtree* quadtree, int index, int parent_m, BitReader* reader);
Quadtree* read_and_build_quadtree(const char* filename) ;

// double calculate_variance(Node* nodes, int index) ;
// double calculate_medvar_maxvar(const Quadtree* quadtree);
// int filtrage(Node* nodes, int index, double sigma, double alpha);
// void filtrage_quadtree(Node* nodes, int total_nodes, double sigma, double alpha);
#endif
