#include <stdio.h>
#include <stdlib.h>
#include "pixmap.h"
#include <math.h>
#include "decompression.h"
#include <string.h>
#include "compression.h"

// int main()
// {
//     const char *filename = "PGM/boat.512.pgm";  // Nom du fichier PGM
//     const char *filenameout = "myboat.512.qtc"; // Nom du fichier PGM

//     PGMImage *image = readPGM(filename);
//     if (!image)
//     {
//         fprintf(stderr, "Erreur lors de la lecture de l'image\n");
//         return 1;
//     }
    

//     // // Allouer le <itableau pour le quadtree
//     Quadtree quadtree;
//     // Calculer le nombre total de nœuds
//     quadtree.size = calculate_total_nodes(image->width);
//     quadtree.depth = calculate_depth(image->width);
//     quadtree.nodes = (Node *)malloc(quadtree.size * sizeof(Node));
//     if (!quadtree.nodes)
//     {
//         perror("Erreur d'allocation pour le quadtree");
//         return 1;
//     }
//     int a = pow(2,quadtree.depth);
//     int b = calculate_total_nodes(a);
//     printf("le tot = %d \n",b);
//     // // Construire le quadtree
//     quadtree.nodes = build_quadtree_suffix(&quadtree, image->pixmap, 0, 0, image->width, image->width, 0);
//     printf("Quadtree construit avec succès !\n");
//     // printf("depth = %d \n", quadtree.depth);
//     for (int i=0; i<10;i++){
//         printf("m=%d e = %d u = %d\n",quadtree.nodes[i].m,quadtree.nodes[i].e,quadtree.nodes[i].u);

//     }


//     // int size = image->width;// Calcul de la taille


//     // double  sigma = calculate_medvar_maxvar(&quadtree);
//     // filtrage_quadtree(quadtree.nodes,calculate_total_nodes(image->width),sigma,1.3);
//     write_quadtree_compressed(filenameout, &quadtree, image->width);

//     Quadtree * quadtreeLue = decode_qtc("boat.512.qtc"); //QTC.lossless/cells.512.qtc
//     // quadtreeLue->size = quadtree.size;
    
//     // quadtreeLue->depth = quadtree.depth;
//     int po = pow(2,quadtree.depth);
//     printf("po = %d\n",po);
//     int c = calculate_total_nodes(po);
//     printf("le depth Lue = %d \n",quadtreeLue->depth);
//     unsigned char * pixmap = (unsigned char*)malloc(po * po);
//     for (int i=0; i<10;i++){
//         printf("LUE m=%d e = %d u = %d\n",quadtreeLue->nodes[i].m,quadtreeLue->nodes[i].e,quadtreeLue->nodes[i].u);

//     }
    
//     reconstruct_pixmap(quadtreeLue, pixmap, po, 0, 0, 0, po);    
//     // draw_segmentation_grid(quadtreeLue, pixmap, po, 0, 0, 0, po); // Haut gauche

//     const char* compression_date = "Wed Jan 10 12:30:00 2025";
//     const char* decompression_date = "Wed Jan 10 12:35:00 2025";
//     write_pgm_binary("Mypeng.512.pgm", pixmap, po, po);
//     // for(int i =0; i<16;i++){
//     //     printf(" pixmap origine [%d] = %d\n",i,image->pixmap[i]);
//     // }
//     // for(int i =0; i<16;i++){
//     //     printf(" pixmap[%d] = %d\n",i,pixmap[i]);
//     // }
    
//     // free(quadtreeLue->nodes);
//     // free(quadtreeLue);
//     free(pixmap);

//     free(quadtreeLue);
//     free(quadtree.nodes);
//     free(image->pixmap);
//     free(image);

//     return 0;
// }



void print_help() {
    printf("Usage: codec [options]\n");
    printf("Options:\n");
    printf("  -c                Encodeur\n");
    printf("  -u                Decodeur\n");
    printf("  -i <input_file>   Spécifie le fichier d'entrée\n");
    printf("  -o <output_file>  Spécifie le fichier de sortie\n");
    printf("  -a <alpha>        Spécifie le seuil pour l'encodage avec perte\n");
    printf("  -g                Affiche la grille de segmentation\n");
    printf("  -h                Affiche cette aide\n");
}

int main(int argc, char* argv[]) {
    int encodeur = 0;
    int decodeur = 0;
    int display_grid = 0;
    double alpha = -1.0;
    const char* input_file = NULL;
    const char* output_file = NULL;
    
    // Analyse des arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-c") == 0) {
            encodeur = 1;
        } else if (strcmp(argv[i], "-u") == 0) {
            decodeur = 1;
        } else if (strcmp(argv[i], "-g") == 0) {
            display_grid = 1;
        } else if (strcmp(argv[i], "-a") == 0) {
            if (i + 1 < argc) {
                alpha = atof(argv[++i]);
            } else {
                fprintf(stderr, "Erreur : valeur de alpha manquante\n");
                return EXIT_FAILURE;
            }
        } else if (strcmp(argv[i], "-i") == 0) {
            if (i + 1 < argc) {
                input_file = argv[++i];
            } else {
                fprintf(stderr, "Erreur : fichier d'entrée manquant\n");
                return EXIT_FAILURE;
            }
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                output_file = argv[++i];
            } else {
                fprintf(stderr, "Erreur : fichier de sortie manquant\n");
                return EXIT_FAILURE;
            }
        } else if (strcmp(argv[i], "-h") == 0) {
            print_help();
            return EXIT_SUCCESS;
        } else {
            fprintf(stderr, "Erreur : option inconnue %s\n", argv[i]);
            return EXIT_FAILURE;
        }
    }

    // Validation des options
    if (encodeur && decodeur) {
        fprintf(stderr, "Erreur : Vous ne pouvez pas activer simultanément l'encodeur (-c) et le decodeur (-d).\n");
        return EXIT_FAILURE;
    }

    if (!encodeur && !decodeur) {
        fprintf(stderr, "Erreur : Vous devez activer soit l'encodeur (-c) soit le decodeur (-d).\n");
        return EXIT_FAILURE;
    }

    if (!input_file) {
        fprintf(stderr, "Erreur : Vous devez spécifier un fichier d'entrée avec l'option -i.\n");
        return EXIT_FAILURE;
    }

    if (!output_file) {
        fprintf(stderr, "Erreur : Vous devez spécifier un fichier de sortie avec l'option -o.\n");
        return EXIT_FAILURE;
    }

    // Exécution des options
    if (encodeur) {
        if (alpha < 0.0) {
            fprintf(stderr, "Erreur : Vous devez spécifier un seuil alpha avec l'option -a pour l'encodage.\n");
            return EXIT_FAILURE;
        }
        
        encode_pgm_to_qtc(input_file, output_file, alpha);
    } else if (decodeur) {
        decode_qtc_to_pgm(input_file, output_file, display_grid);
    }

    return EXIT_SUCCESS;
}