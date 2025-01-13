#ifndef PIXMAP_H
#define PIXMAP_H

typedef struct{
    int width;
    int height;
    int max_gray;
    unsigned char * pixmap;
}PGMImage;

PGMImage * readPGM(const char * filename);
int calculate_depth(int size);
int* read_pixmap(const char* filename, int* width, int* height);
// void write_pixmap(const char* filename, int* pixmap, int width, int height);
// void reconstruct_pixmap(Quadtree* qt, int* pixmap, int x, int y, int size, int width, int index);
void write_pgm_binary(const char* filename, unsigned char* pixmap, int width, int height) ;
int calculate_total_nodes(int image_size) ;
void save_segmented_image(const char* filename, unsigned char* pixmap, int width, int height) ;
#endif
