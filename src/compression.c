#include <time.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "compression.h"

#include "decompression.h"
#include "file_utile.h"


// ecrire le header (non final)
void write_header(FILE* file, const char * date_buffer) {
    // En-tête : Code d'identification
    fprintf(file, "Q1\n");

    fprintf(file, "%s", date_buffer);

    // Placeholder pour le taux de compression (sera mis à jour à la fin)
    fprintf(file, "# compression rate 000.00%\n");
}

// Mettre à jour l'en-tete avec le taux de compression.
void update_compression_rate(FILE * file, const char * date_buffer, double compression_rate) {
    fseek(file, 0, SEEK_SET);
    fprintf(file, "%s\n", "Q1");
    fprintf(file, "%s", date_buffer);
    fprintf(file, "# compression rate %05.2f%%\n", compression_rate); // Longueur fixe
}


// Fonction principale pour écrire le quadtree compressé
void write_quadtree_compressed(const char* filename, Quadtree* quadtree, int taille_image_bits) {
    FILE* file = fopen(filename, "wb+");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier de sortie");
        return;
    }
    // Obtenir la date et l'heure actuelles
    time_t now = time(NULL);
    struct tm* local_time = localtime(&now);
    char date_buffer[50];
    strftime(date_buffer, sizeof(date_buffer), "# %a %b %d %H:%M:%S %Y\n", local_time);
    
    // Variables pour la gestion des bits
    unsigned char bit_buffer = 0;
    int buffer_count = 0;
    int count = 0;

    //ecriture de header
    write_header(file, date_buffer);
    unsigned char bit_buffer8 = 0;
    int buffer_count8 = 0;
    // Écriture de la profondeur du quadtree
    write_bits(file, quadtree->depth, 8, &bit_buffer, &buffer_count);
    int depth = read_bits(file,8,&bit_buffer8, &buffer_count8);
    // printf("aaaaaaaaaa 999a9a = %d\n",depth);
    // Écriture des données des nœuds
    for (int i = 0; i < quadtree->size; i++) {
        Node node = quadtree->nodes[i];

        // Ne pas écrire si le parent est uniforme
        if (i > 0 && quadtree->nodes[get_parent_index(i)].u == 1) {
            continue;
        }
        // Écriture spéciale pour le 4e fils
        if (is_fourth_child(i) && i > 0) {
            if (node.feuille == 1) {
                continue;
            }
            if (node.e == 0) {
                write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
                write_bits(file, node.u, 1, &bit_buffer, &buffer_count);
                count += 3;
                continue;
            } else {
                write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
                count += 2;
                continue;
            }
        }
        // Écrire la moyenne (toujours 8 bits)
        write_bits(file, node.m, 8, &bit_buffer, &buffer_count);
        count += 8;

        // Si le nœud est une feuille, passer au suivant
        if (node.feuille == 1) {
            continue;
        }
        // Écrire l'erreur (e) et l'uniformité (u)
        if (node.e == 0) {
            write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
            write_bits(file, node.u, 1, &bit_buffer, &buffer_count);
            count += 3;
        } else {
            write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
            count += 2;
        }
    }
    // Vider le buffer si nécessaire
    if (buffer_count > 0) {
        fputc(bit_buffer, file);
    }
    // Ajuster le comptage des bits pour les aligner sur un octet
    if (count % 8 != 0) {
        count += 8 - count % 8;
    }
    // Calculer le taux de compression

    double taux = (double)count / taille_image_bits * 100;
    printf("le taux = %05.2f%%\n",taux);
    // Mettre à jour l'en-tête avec le taux de compression
    // update_compression_rate(file, date_buffer,taux);
    //Fermer le fichier 
    fclose(file);
    // printf("Données compressées écrites dans %s\n", filename);
}

double calculate_variance(Node* nodes, int index) {
    // Vérifier si le nœud est une feuille
    if (nodes[index].feuille) {
        nodes[index].variance = 0.0; // Pas de variance pour une feuille
        return 0.0;
    }

    // Indices des fils
    int child1 = 4 * index + 1;
    int child2 = 4 * index + 2;
    int child3 = 4 * index + 3;
    int child4 = 4 * index + 4;

    // Récupérer les moyennes des fils
    double m1 = nodes[child1].m;
    double m2 = nodes[child2].m;
    double m3 = nodes[child3].m;
    double m4 = nodes[child4].m;

    // Récupérer les variances des fils
    double v1 = nodes[child1].variance;
    double v2 = nodes[child2].variance;
    double v3 = nodes[child3].variance;
    double v4 = nodes[child4].variance;

    // Moyenne du nœud courant
    double m = nodes[index].m;

    // Calculer \(\mu\) en appliquant la formule
    double mu = v1 + pow(m - m1, 2) +
                v2 + pow(m - m2, 2) +
                v3 + pow(m - m3, 2) +
                v4 + pow(m - m4, 2);

    // Calculer \(\nu = \sqrt{\mu / 4}\)
    nodes[index].variance = sqrt(mu) / 4.0;

    return nodes[index].variance;
}
double calculate_medvar_maxvar(const Quadtree* quadtree) {
    double sum_variance = 0.0;
    double max_variance = 0.0;
    double medvar;
    double maxvar;
    double sigma ;
    int count = 0;

    for (int i = 0; i < quadtree->size; i++) {
        if (!quadtree->nodes[i].feuille) { // Ignorer les feuilles
            double variance = calculate_variance(quadtree->nodes,i);
            sum_variance += variance;
            if (variance > max_variance) {
                max_variance = variance;
            }
            count++;
        }
    }

    if (count > 0) {
        medvar = sum_variance / count;
    } else {
        medvar = 0.0;
    }

    maxvar = max_variance;
    sigma = (maxvar > 0) ? (medvar / maxvar) : 0.0; // Éviter la division par zéro
    return sigma;
}



// Fonction de filtrage
int filtrage(Node* nodes, int index, double sigma, double alpha) {
    Node* node = &nodes[index];

    // Si le nœud est déjà uniforme
    if (node->u == 1) {
        return 1;
    }

    // Si le nœud est une feuille
    if (node->feuille == 1) {
        return 0;
    }

    // Descente dans les nœuds inférieurs
    int child1 = 4 * index + 1;
    int child2 = 4 * index + 2;
    int child3 = 4 * index + 3;
    int child4 = 4 * index + 4;

    int entier_s = 0;
    entier_s += filtrage(nodes, child1, sigma * alpha, alpha);
    entier_s += filtrage(nodes, child2, sigma * alpha, alpha);
    entier_s += filtrage(nodes, child3, sigma * alpha, alpha);
    entier_s += filtrage(nodes, child4, sigma * alpha, alpha);

    // Vérification si le nœud courant est uniforme
    if (entier_s == 4) { // Tous les fils sont déjà uniformes
        // Calcul de la variance locale
        double variance_locale = calculate_variance(nodes, index);

        // Vérifier si la variance est inférieure au seuil sigma
        if (variance_locale < sigma) {
            node->e = 0; // Erreur nulle
            node->u = 1; // Déclaré uniforme
            return 1;
        }
    }

    return 0;
}

// Fonction principale pour filtrer le quadtree
void filtrage_quadtree(Node* nodes, int total_nodes, double sigma, double alpha) {
    filtrage(nodes, 0, sigma, alpha); // Filtrage depuis la racine (index 0)
}

void encode_pgm_to_qtc(const char* input_file, const char* output_file, double alpha){
    
    PGMImage * image = readPGM(input_file);
    if (!image)
    {
        fprintf(stderr, "Erreur lors de la lecture de l'image\n");
        exit(1);
    }
    
    
    Quadtree* quadtree = build_quadtree(image,alpha);
    
    unsigned char taille_image_bits = image->height * image->width * 8; // la taille de l'image origine en bits
    
    if (alpha != 0){

    double  sigma = calculate_medvar_maxvar(quadtree);
    filtrage_quadtree(quadtree->nodes,calculate_total_nodes(image->width),sigma,alpha);
        
    }
    write_quadtree_compressed(output_file, quadtree, taille_image_bits);
    

    free(image); //liberer l'image
    free(quadtree->nodes);
    free(quadtree); // liberer le quadtree

}

