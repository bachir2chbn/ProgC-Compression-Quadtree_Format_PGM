#ifndef COMPRESSION_H
#define COMPRESSION_H
#include "quadtree.h"
// int filtrage(Node* nodes, int index, double sigma, double alpha) ;
void write_quadtree_compressed(const char* filename, Quadtree* quadtree,int tailleO) ;
// void filtrage_quadtree(Node* nodes, int total_nodes, double sigma, double alpha) ;
// double calculate_variance(Node* nodes, int index);
// double calculate_medvar_maxvar(const Quadtree* quadtree);
void encode_pgm_to_qtc(const char* input_file, const char* output_file, double alpha);
#endif
