#include <stdio.h>
#include <stdlib.h>
#include "pixmap.h"
#include "decompression.h"

#include "compression.h"

int main()
{
    const char *filename = "PGM/TEST4x4.pgm";  // Nom du fichier PGM
    const char *filenameout = "MyTEST4x4.qtc"; // Nom du fichier PGM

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
    // // Construire le quadtree
    quadtree.nodes = build_quadtree_suffix(&quadtree, image->pixmap, 0, 0, image->width, image->width, 0);
    printf("Quadtree construit avec succès !\n");
    printf("depth = %d \n", quadtree.depth);
    for (int i=0; i<quadtree.size;i++){
        printf("m=%d e = %d\n",quadtree.nodes[i].m,quadtree.nodes[i].e);

    }
    // printf("total noeuds = %d\n", calculate_total_nodes(image->width));
    // //  display(quadtree);
    // printf("*****************************\n");

    // int size = image->width;                // Calcul de la taille
    // printf("Taille demandée : %d\n", size); // Vérifier la taille ici

    // if (size <= 0)
    // {
    //     fprintf(stderr, "Erreur : taille invalide pour malloc: %d\n", size);
    //     exit(EXIT_FAILURE);
    // }

    // // int * pixmap = (int*)malloc(sizeof(int)*size*size*5-4);

    // // int * pixmap = (int*)malloc(sizeof(int)*size*size);
    // // int pixmap[76]={0};
    // // printf("aaaaaaa\n");
    // // reconstruct_pixmap(&quadtree,pixmap,0,0,image->width * image->width,image->width, 0);
    // // rangee(pixmap,size*size*5-4,pixmap2);
    // double sigma = calculate_medvar_maxvar(&quadtree);

    // // for(int i=0; i< 76; i++){
    // //     // if (a < pow(4,calculate_depth(image->width))){
    // //         printf("%d ",pixmap[i]);

    // // }
    // filtrage_quadtree(quadtree.nodes, calculate_total_nodes(image->width), sigma, 0.0);
    // // printf("apres le filtre ***************\n");
    // //  display(quadtree);
    // // for (int i=0; i < 10; i++){
    // //     printf("m=%d ",pixmap[i]);
    // // }
    fprintf(stderr,"8888888\n");
    write_quadtree_compressed(filenameout, &quadtree, image->width);

    Quadtree * quadtreeLue = decode_quadtree("TEST4x4.qtc");
    printf("depth = %d\n",quadtreeLue->depth);
    for(int i=0; i<quadtreeLue->size;i++){
        printf("m=%d e = %d u = %d \n",quadtreeLue->nodes[i].m,quadtreeLue->nodes[i].e,quadtreeLue->nodes[i].u);
    }
    free(quadtreeLue->nodes);
    free(quadtreeLue);
    // // free(pixmap);
    // // free(pixmap2);

    free(quadtree.nodes);
    free(image->pixmap);
    free(image);

    return 0;
}
