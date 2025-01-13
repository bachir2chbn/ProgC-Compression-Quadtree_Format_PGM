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
// void build_quadtree_from_file(Quadtree* quadtree, int index, int parent_m, BitReader* reader);
// Quadtree* read_and_build_quadtree(const char* filename) ;
int read_header(FILE* file, char* identifier, char* metadata) ;
unsigned char read_bits(FILE* file, int bit_count, unsigned char* buffer, int* buffer_count) ;
Quadtree* decode_qtc(const char* filename);
void rebuild_quadtree(Quadtree* quadtree, FILE* file, unsigned char* bit_buffer, int* buffer_count) ;
void handle_leaf_node(Quadtree* quadtree, Node* node, int index, FILE* file, unsigned char* bit_buffer, int* buffer_count) ;
void handle_non_leaf_node(FILE* file, Node* node, unsigned char* bit_buffer, int* buffer_count, int index) ;
void interpolate_fourth_child(Quadtree* quadtree, Node* node, int index) ;
void handle_uniform_block(Quadtree* quadtree, Node* node, int index) ;
// double calculate_variance(Node* nodes, int index) ;
// double calculate_medvar_maxvar(const Quadtree* quadtree);
// int filtrage(Node* nodes, int index, double sigma, double alpha);
// void filtrage_quadtree(Node* nodes, int total_nodes, double sigma, double alpha);
void decode_qtc_to_pgm(const char* input_file, const char* output_file, int display_grid);

#endif
