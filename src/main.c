#include <stdio.h>
#include <stdlib.h>
#include "pixmap.h"
#include <math.h>
#include "decompression.h"

#include "compression.h"

int main()
{
    const char *filename = "PGM/TEST4x4.pgm";  // Nom du fichier PGM
    const char *filenameout = "myTEST4x4.qtc"; // Nom du fichier PGM

    PGMImage *image = readPGM(filename);
    if (!image)
    {
        fprintf(stderr, "Erreur lors de la lecture de l'image\n");
        return 1;
    }
    

    // // Allouer le <itableau pour le quadtree
    Quadtree quadtree;
    // Calculer le nombre total de nœuds
    quadtree.size = calculate_total_nodes(image->width);
    quadtree.depth = calculate_depth(image->width);
    quadtree.nodes = (Node *)malloc(quadtree.size * sizeof(Node));
    if (!quadtree.nodes)
    {
        perror("Erreur d'allocation pour le quadtree");
        return 1;
    }
    int a = pow(2,quadtree.depth);
    int b = calculate_total_nodes(a);
    printf("le tot = %d \n",b);
    // // Construire le quadtree
    quadtree.nodes = build_quadtree_suffix(&quadtree, image->pixmap, 0, 0, image->width, image->width, 0);
    printf("Quadtree construit avec succès !\n");
    printf("depth = %d \n", quadtree.depth);
    // for (int i=0; i<10;i++){
    //     printf("m=%d e = %d u = %d\n",quadtree.nodes[i].m,quadtree.nodes[i].e,quadtree.nodes[i].u);

    // }


    // int size = image->width;// Calcul de la taille


    double  sigma = calculate_medvar_maxvar(&quadtree);
    filtrage_quadtree(quadtree.nodes,calculate_total_nodes(image->width),sigma,0.0);
    write_quadtree_compressed(filenameout, &quadtree, image->width);

    Quadtree * quadtreeLue = decode_quadtree("myTEST4x4.qtc"); //QTC.lossless/cells.512.qtc
    // quadtreeLue->size = quadtree.size;
    // quadtreeLue->depth = quadtree.depth;
    int po = pow(2,quadtree.depth);
    int c = calculate_total_nodes(po);
    // printf("le tot Lue = %d \n",quadtreeLue->size);
    unsigned char * pixmap = (unsigned char*)malloc(po * po);
    // for (int i=0; i<10;i++){
    //     printf("LUE m=%d e = %d u = %d\n",quadtreeLue->nodes[i].m,quadtreeLue->nodes[i].e,quadtreeLue->nodes[i].u);

    // }
    
    reconstruct_pixmap(quadtreeLue, pixmap, po, 0, 0, 0, po);    


    const char* compression_date = "Wed Jan 10 12:30:00 2025";
    const char* decompression_date = "Wed Jan 10 12:35:00 2025";
    write_pgm_binary("Mypeng.512.pgm", pixmap, po, po, compression_date, decompression_date);
    // for(int i =0; i<10;i++){
    //     printf(" pixmap origine [%d] = %d\n",i,image->pixmap[i]);
    // }
    // for(int i =0; i<10;i++){
    //     printf(" pixmap[%d] = %d\n",i,pixmap[i]);
    // }
    
    // free(quadtreeLue->nodes);
    // free(quadtreeLue);
    free(pixmap);


    free(quadtree.nodes);
    free(image->pixmap);
    free(image);

    return 0;
}
