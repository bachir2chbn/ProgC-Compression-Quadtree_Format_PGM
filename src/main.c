/**
 * @file main.c
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Point d'entree du programme de compression/decompression d'images PGM.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier contient la fonction main qui gere l'analyse des arguments
 * de la ligne de commande et lance l'encodage (PGM -> QTC) ou le
 * decodage (QTC -> PGM) selon les options fournies par l'utilisateur.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "decompression.h"
#include "compression.h"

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
    double alpha = 0.0;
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

    
    // Exécution des options
    if (encodeur) {
        if (!output_file) {
            output_file = "out.qtc";
        }
        encode_pgm_to_qtc(input_file, output_file, alpha);
        
    } else if (decodeur) {
        if (!output_file) {
            output_file = "out.pgm";
        }
        decode_qtc_to_pgm(input_file, output_file, display_grid);
    }

    return EXIT_SUCCESS;
}