/**
 * @file compression.c
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Implementation des fonctions de compression d'images PGM en format QTC.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier implemente l'encodage d'une image PGM en fichier compresse QTC.
 * Il inclut l'ecriture de l'en-tete, le parcours du quadtree pour l'ecriture
 * binaire, le calcul de variance, le filtrage par seuil alpha, et le calcul
 * du taux de compression.
 */

#include <time.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "compression.h"
#include "file_utile.h"


// ecrire le header (non final)
/**
 * @brief Écrit l'en-tête d'un fichier compressé QTC.
 *
 * Cette fonction initialise l'en-tête d'un fichier compressé au format QTC en y inscrivant
 * un identifiant de format, une date, et un espace réservé pour le taux de compression.
 *
 * @param file Pointeur vers le fichier dans lequel écrire l'en-tête.
 * @param date_buffer Chaîne de caractères contenant la date et l'heure au format texte.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 * La valeur du taux de compression est temporairement définie à `00.000%` et sera
 *       mise à jour ultérieurement à l'aide de la fonction `update_compression_rate`.
 */
static void write_header(FILE* file, const char * date_buffer) {
    // En-tête : Code d'identification
    fprintf(file, "Q1\n");

    fprintf(file, "%s", date_buffer);

    // ecrure  le taux de compression (sera mis à jour à la fin)
    fprintf(file, "# compression rate 000.00%%\n");
}


// Mettre à jour l'en-tete avec le taux de compression.
/**
 * @brief Met à jour l'en-tête d'un fichier QTC avec le taux de compression final.
 *
 * Cette fonction réécrit l'en-tête d'un fichier QTC en y ajoutant le taux de compression
 * calculé. Elle retourne au début du fichier pour réécrire l'identifiant, la date, et
 * mettre à jour le champ du taux de compression.
 *
 * @param file Pointeur vers le fichier compressé.
 * @param date_buffer Chaîne de caractères contenant la date et l'heure au format texte.
 * @param compression_rate Taux de compression calculé, exprimé en pourcentage.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 * La fonction utilise `fseek` pour revenir au début du fichier et réécrire l'en-tête.
 */
static void update_compression_rate(FILE * file, const char * date_buffer, double compression_rate) {
    fseek(file, 0, SEEK_SET);
    fprintf(file, "%s\n", "Q1");
    fprintf(file, "%s", date_buffer);
    if (compression_rate > 100){
        fprintf(file, "# compression rate %05.2f%%\n", compression_rate); // Longueur fixe
    }
    else if(compression_rate < 10) 
    {
        fprintf(file, "# compression rate 0%05.3f%%\n", compression_rate); // Longueur fixe
    
    }
    else{
        fprintf(file, "# compression rate %05.3f%%\n", compression_rate); // Longueur fixe

    }
}


// Fonction principale pour écrire le quadtree compressé
/**
 * @brief Écrit un quadtree compressé dans un fichier binaire.
 *
 * Cette fonction enregistre les données compressées d'un quadtree dans un fichier binaire.
 * Elle calcule également le taux de compression et met à jour l'en-tête avec ce taux.
 *
 * @param filename Nom du fichier de sortie.
 * @param quadtree Pointeur vers la structure du quadtree à compresser.
 * @param taille_image_bits Taille de l'image (en pixels) utilisée pour calculer le taux de compression.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 *       La fonction suppose que le fichier est ouvert en mode binaire et qu'il peut être
 *       modifié en lecture et écriture (`wb+`).
 */
static void write_quadtree_compressed(const char* filename, Quadtree* quadtree, int taille_image_bits) {
    // Vérification des paramètres
    if (!filename || !quadtree || quadtree->depth <= 0 || quadtree->size <= 0 || taille_image_bits <= 0) {
        fprintf(stderr, "Erreur : Paramètres invalides pour write_quadtree_compressed\n");
        return;
    }

    // Ouvrir le fichier en mode binaire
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


    // Écriture de la profondeur du quadtree
    write_bits(file, quadtree->depth, 8, &bit_buffer, &buffer_count);

    // Parcours des nœuds du quadtree pour écrire les données compressées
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
    unsigned int a = taille_image_bits * taille_image_bits * 8;
    double taux = (double)count / a * 100;
    // Mettre à jour l'en-tête avec le taux de compression
    update_compression_rate(file, date_buffer,taux);

    //Fermer le fichier 
    fclose(file);
    printf("Le fichier QTC sauvegardée dans %s\n", filename);

}


/**
 * @brief Calcule la variance d'un nœud non-feuille dans un quadtree.
 *
 * Cette fonction calcule la variance d'un nœud en fonction des variances et moyennes
 * de ses quatre fils, ainsi que de sa propre moyenne. La variance est utilisée pour
 * évaluer l'uniformité d'un bloc dans le quadtree.
 *
 * @param nodes Tableau de nœuds représentant le quadtree.
 * @param index Indice du nœud courant dans le tableau.
 *
 * @return double La variance calculée pour le nœud courant.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 *      Si le nœud est une feuille, la variance est fixée à 0.
 */
static double calculate_variance(Node* nodes, int index) {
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



/**
 * @brief Calcule la variance moyenne et le taux de compression (sigma) d'un quadtree.
 *
 * Cette fonction parcourt tous les nœuds non-feuilles du quadtree, calcule leur variance
 * et détermine la variance moyenne (medvar), la variance maximale (maxvar) et le rapport
 * sigma (\f$\sigma = \frac{\text{medvar}}{\text{maxvar}}\f$).
 *
 * @param quadtree Pointeur constant vers la structure du quadtree.
 *
 * @return double Le rapport sigma (\f$\sigma\f$) calculé à partir des variances.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 *      Si aucun nœud non-feuille n'est trouvé, sigma est fixé à 0.
 */
static double calculate_medvar_maxvar(const Quadtree* quadtree) {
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



/**
 * @brief Applique un filtrage récursif pour déclarer les nœuds uniformes dans un quadtree.
 *
 * Cette fonction parcourt récursivement les nœuds d'un quadtree, calcule leur variance locale,
 * et déclare un nœud uniforme si tous ses fils sont uniformes et si sa variance est inférieure
 * au seuil donné (\f$\sigma\f$). Le seuil peut être ajusté avec un facteur \f$\alpha\f$.
 *
 * @param nodes Tableau de nœuds représentant le quadtree.
 * @param index Indice du nœud courant dans le tableau.
 * @param sigma Seuil utilisé pour décider si un nœud est uniforme.
 * @param alpha Facteur d'ajustement du seuil pour les nœuds descendants.
 *
 * @return int Retourne 1 si le nœud courant est uniforme, 0 sinon.
 *
 * @note  Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 *      Si un nœud est déjà uniforme ou s'il est une feuille, il est automatiquement déclaré uniforme.
 */
static int filtrage(Node* nodes, int index, double sigma, double alpha) {
    Node* node = &nodes[index];

    // Si le nœud est déjà uniforme
    if (node->u == 1) {
        return 1;
    }

    // Si le nœud est une feuille
    if (node->feuille == 1) {
        return 1;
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
/**
 * @brief Applique un filtrage global sur un quadtree pour déclarer les nœuds uniformes.
 *
 * Cette fonction applique le processus de filtrage à partir de la racine du quadtree
 * en utilisant un seuil (\f$\sigma\f$) et un facteur d'ajustement (\f$\alpha\f$). 
 * Le filtrage parcourt récursivement tous les nœuds pour déterminer leur uniformité.
 *
 * @param nodes Tableau de nœuds représentant le quadtree.
 * @param inex  l'indice 0 la racine
 * @param sigma Seuil de variance utilisé pour décider si un nœud est uniforme.
 * @param alpha Facteur d'ajustement du seuil pour les nœuds descendants.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `compression.c`.
 *       Cette fonction est une interface simplifiée qui démarre le filtrage depuis
 *       la racine du quadtree (indice 0).
 */
static void filtrage_quadtree(Node* nodes, int indice, double sigma, double alpha) {
    filtrage(nodes, indice, sigma, alpha); // Filtrage depuis la racine (index 0)
}



/**
 * @brief Encode une image PGM en un fichier compressé au format QTC.
 *
 * Cette fonction lit une image au format PGM, construit un quadtree pour représenter
 * l'image, applique un filtrage en fonction d'un paramètre `alpha` si celui-ci est non nul,
 * et écrit les données compressées dans un fichier QTC.
 *
 * @param input_file Nom du fichier d'entrée au format PGM.
 * @param output_file Nom du fichier de sortie au format QTC.
 * @param alpha Paramètre de filtrage pour ajuster le seuil de variance (si non nul).
 *
 * @note La fonction alloue dynamiquement de la mémoire pour la structure `PGMImage` et
 *       le `Quadtree`. Ces ressources sont libérées à la fin de l'opération.
 */
void encode_pgm_to_qtc(const char* input_file, const char* output_file, double alpha){
    
    PGMImage * image = readPGM(input_file);
    if (!image)
    {
        fprintf(stderr, "Erreur lors de la lecture de l'image\n");
        exit(1);
    }
    
    
    Quadtree* quadtree = build_quadtree(image);
    
    
    if (alpha  ){
    
        double sigma =  calculate_medvar_maxvar(quadtree);
        filtrage_quadtree(quadtree->nodes,0,sigma,alpha);
        
    }
    write_quadtree_compressed(output_file, quadtree, image->height);
    

    free(image); //liberer l'image
    free(quadtree->nodes);
    free(quadtree); // liberer le quadtree

}

