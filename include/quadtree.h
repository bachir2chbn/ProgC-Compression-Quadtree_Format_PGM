#ifndef QUADTREE_H
#define QUADTREE_H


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
// void write_quadtree_compressed(const char* filename, Quadtree* quadtree,int tailleO)

#endif