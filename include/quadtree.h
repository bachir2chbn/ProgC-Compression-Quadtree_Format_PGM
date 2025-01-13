#ifndef QUADTREE_H
#define QUADTREE_H
#include"pixmap.h"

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
int get_parent_index(int node_index);
unsigned char calculate_mean(unsigned char* pixmap, int x, int y, int size, int width);
Node* build_quadtree_suffix(Quadtree *quadtree, unsigned char* pixmap, int x, int y, int size, int width, int index);
Quadtree* build_quadtree(PGMImage* image, double alpha);
// void write_quadtree_compressed(const char* filename, Quadtree* quadtree,int tailleO)
void reconstruct_pixmap(Quadtree* tree, unsigned char* pixmap, int width, int nodeIndex, int startX, int startY, int size) ;
// void construct_pixmap_from_quadtree(Quadtree* quadtree, unsigned char* pixmap, int pixmap_size);
// void fill_block(unsigned char* pixmap, int pixmap_size, unsigned char value, int node_index, int depth, int block_size);
// void compute_block_position(int node_index, int depth, int* x, int* y);
void draw_segmentation_grid(Quadtree* tree, unsigned char* pixmap, int width, int nodeIndex, int startX, int startY, int size) ;
#endif