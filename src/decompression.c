/**
 * @file decompression.c
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Implementation des fonctions de decompression de fichiers QTC en images PGM.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier implemente le decodage d'un fichier compresse QTC en image PGM.
 * Il inclut la lecture de l'en-tete QTC, la reconstruction du quadtree a partir
 * des donnees compressees, la generation de l'image et le dessin de la grille
 * de segmentation.
 */

#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "decompression.h"
#include "file_utile.h"


// Fonction pour lire l'en-tête d'un fichier QTC
/**
 * @brief Lit l'en-tête d'un fichier QTC.
 *
 * Cette fonction lit l'identifiant du format et les métadonnées (telles que la date
 * et le taux de compression) d'un fichier compressé au format QTC.
 *
 * @param file Pointeur vers le fichier QTC à lire.
 * @param identifier Pointeur vers une chaîne de caractères où l'identifiant (2 caractères) sera stocké.
 * @param metadata Pointeur vers une chaîne de caractères où les métadonnées seront stockées.
 *                (assurez-vous que cette chaîne a une taille suffisante, par exemple 256 octets).
 *
 * @return int Retourne 0 si l'en-tête a été lu avec succès, -1 en cas d'erreur.
 *         - Erreur de lecture de l'identifiant.
 *         - Erreur de lecture des métadonnées.
 */
static int read_header(FILE* file, char* identifier, char* metadata) {
    // Lire l'identifiant
    if (fscanf(file, "%2s\n", identifier) != 1) {
        fprintf(stderr, "Erreur : Impossible de lire l'identifiant\n");
        return -1;
    }

    // Lire les métadonnées (date et taux de compression)
    if (fgets(metadata, 256, file) == NULL) {
        fprintf(stderr, "Erreur : Impossible de lire les métadonnées\n");
        return -1;
    }
    if (fgets(metadata, 256, file) == NULL) {
        fprintf(stderr, "Erreur : Impossible de lire les métadonnées\n");
        return -1;
    }
    return 0;
}


// fonction pour detecter si le noeud est une feuille
/**
 * @brief Détermine si un nœud est une feuille dans un quadtree.
 *
 * Cette fonction identifie si un nœud, donné par son index, est une feuille 
 * dans la structure du quadtree. Un nœud est considéré comme une feuille si 
 * son index est supérieur ou égal à l'indice de début des feuilles, calculé 
 * à partir du nombre total de nœuds et de la profondeur du quadtree.
 *
 * @param index Index du nœud à vérifier.
 * @param total_nodes Nombre total de nœuds dans le quadtree.
 * @param depth Profondeur du quadtree (le nombre de niveaux dans l'arbre).
 *
 * @return int Retourne 1 si le nœud est une feuille, 0 sinon.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `decompression.c`.
 * Les feuilles sont définies comme les nœuds situés au dernier niveau 
 *       (niveau maximal) du quadtree.
 */
static int is_leaf(int index, int total_nodes, int depth) {
    // Calculer l'indice de départ des feuilles
    int terminal_start_index = total_nodes - pow(4, depth);

    // Vérifier si l'index est dans la plage des feuilles
    return index >= terminal_start_index;
}




/**
 * @brief Reconstruit un quadtree à partir des données compressées d'un fichier QTC.
 *
 * Cette fonction parcourt les données compressées d'un fichier et reconstruit chaque nœud
 * du quadtree en respectant les propriétés définies (uniformité, erreurs, feuilles, etc.).
 * Les données sont extraites via une lecture binaire à l'aide d'un buffer.
 *
 * @param quadtree Pointeur vers la structure du quadtree à reconstruire.
 * @param file Pointeur vers le fichier compressé contenant les données du quadtree.
 * @param bit_buffer Pointeur vers un buffer utilisé pour la lecture des bits.
 * @param buffer_count Pointeur vers le compteur de bits restants dans le buffer.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `decompression.c`.
 * La fonction assume que le quadtree a déjà été alloué, ainsi que son tableau de nœuds.
 *       Les paramètres doivent être valides avant l'appel.
 */
static void rebuild_quadtree(Quadtree* quadtree, FILE* file, unsigned char* bit_buffer, int* buffer_count) {
    // Vérifaction des paramètres
    if (!quadtree || !file || !bit_buffer || !buffer_count) {
        fprintf(stderr, "Erreur : Paramètres invalides pour rebuild_quadtree\n");
        return;
    }

    // Parcours de tous les noeuds
    for (int nodeIndex = 0; nodeIndex < quadtree->size; nodeIndex++) {
        Node* node = &quadtree->nodes[nodeIndex]; // Accès au noeud courant 

        // Gestion du parent
        Node* parent = (nodeIndex == 0) ? NULL : &quadtree->nodes[get_parent_index(nodeIndex)];
        if (nodeIndex != 0 && parent == NULL) {
            fprintf(stderr, "Erreur : Parent introuvable pour le nœud %d\n", nodeIndex);
            continue;
        }

        // Si le parent est uniforme, le noeud hérite des propriétés du parent
        if (parent && parent->u == 1) {
            node->m = parent->m;
            node->e = 0;
            node->u = 1;
            if (is_leaf(nodeIndex,quadtree->size,quadtree->depth)){
                node->feuille=1;
            }
            else{
                node->feuille=0;
            }
            continue;
        }

        // Si le nœud est une feuille
        if (is_leaf(nodeIndex, quadtree->size, quadtree->depth)) {
            if (!is_fourth_child(nodeIndex)) { //si le noeud n'est pas le 4 eme fils
                // Lecture de la moyenne pour les 3 premiers fils
                node->m = read_bits(file, 8, bit_buffer, buffer_count);
            } else {
                // Calcul de la moyenne pour le 4ᵉ fils par interpolation
                if (nodeIndex < 3) {
                    fprintf(stderr, "Erreur : Indices invalides pour interpoler m4 au nœud %d\n", nodeIndex);
                    continue;
                }
                Node* firstChild = &quadtree->nodes[nodeIndex - 3];
                Node* secondChild = &quadtree->nodes[nodeIndex - 2];
                Node* thirdChild = &quadtree->nodes[nodeIndex - 1];

                node->m = (4 * parent->m + parent->e) -
                          (firstChild->m + secondChild->m + thirdChild->m);
            }
            node->e = 0;
            node->u = 1; // Les feuilles sont toujours uniformes
            node->feuille=1;
            continue;
        }

        // Si le nœud est interne
        node->feuille=0; // le declarer comme no feuille (interne)
        
        // Lecture de la moyenne
        if (nodeIndex== 0 || !is_fourth_child(nodeIndex)) {
            node->m = read_bits(file, 8, bit_buffer, buffer_count);
        } else {
            // Calcul de la moyenne pour le 4ᵉ fils
            Node* firstChild = &quadtree->nodes[nodeIndex - 3];
            Node* secondChild = &quadtree->nodes[nodeIndex - 2];
            Node* thirdChild = &quadtree->nodes[nodeIndex - 1];

            node->m = (4 * parent->m + parent->e) -
                      (firstChild->m + secondChild->m + thirdChild->m);
        }

        // Lire epsilon
        node->e = read_bits(file, 2, bit_buffer, buffer_count);

        // Lire uniform si epsilon == 0
        if (node->e == 0) {
            node->u = read_bits(file, 1, bit_buffer, buffer_count);
        } else {
            node->u = 0;
        }
    }
}



/**
 * @brief Décode un fichier compressé QTC en un quadtree.
 *
 * Cette fonction lit un fichier compressé au format QTC, extrait les métadonnées
 * et reconstruit la structure du quadtree en utilisant les données compressées.
 *
 * @param filename Nom du fichier compressé à lire.
 *
 * @return Quadtree* Pointeur vers le quadtree reconstruit, ou NULL en cas d'erreur.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `decompression.c`.
 * La fonction alloue dynamiquement de la mémoire pour la structure Quadtree
 *       et ses nœuds. libérer cette mémoire après utilisation
 *       en appelant `free(quadtree->nodes)` puis `free(quadtree)`.
 */
static Quadtree* decode_qtc(const char* filename) {
    // Ouverture du fichier en mode binaire
    FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier compressé");
        return NULL;
    }

    // Variables pour stocker les métadonnées du fichier
    char identifier[3];
    char metadata[256];
    int depth;

    // Lecture de l'en-tête du fichier
    if (read_header(file, identifier, metadata) != 0) {
        fclose(file);
        return NULL;
    }

    // Variables pour la gestion des bits
    unsigned char bit_buffer = 0;
    int buffer_count = 0;

    //lecture de la profendeur 
    depth = read_bits(file, 8, &bit_buffer, &buffer_count);
    if (depth <= 0) {
        fprintf(stderr, "Erreur : Profondeur invalide lue dans le fichier (%d).\n", depth);
        fclose(file);
        return NULL;
    }

    // Allocation dynamique pour le quadtree
    Quadtree* quadtree = malloc(sizeof(Quadtree));
    if (!quadtree) {
        fprintf(stderr, "Erreur : Échec de l'allocation de mémoire pour le quadtree.\n");
        fclose(file);
        return NULL;
    }
    
    //remplisaage du quadtree
    quadtree->depth = depth;
    quadtree->size = (pow(4, depth + 1) - 1) / 3;
    
    //Allocation dynamique pour les noeud de quadtree
    quadtree->nodes = malloc(quadtree->size * sizeof(Node));
    if (!quadtree->nodes) {
        fprintf(stderr, "Erreur : Échec de l'allocation de mémoire pour les nœuds du quadtree.\n");
        free(quadtree);
        fclose(file);
        return NULL;
    }

    //Reconstruction du quadtree à partir des données du fichier
    rebuild_quadtree(quadtree, file, &bit_buffer, &buffer_count);

    // Vérification de cohérence (facultative)
    if (quadtree->size <= 0 || quadtree->nodes == NULL) {
        fprintf(stderr, "Erreur : Quadtree reconstruit invalide.\n");
        free(quadtree->nodes);
        free(quadtree);
        fclose(file);
        return NULL;
    }

    //fermeture du fichier
    fclose(file);

    return quadtree;
}





/**
 * @brief Dessine une grille de segmentation sur une image en fonction d'un quadtree.
 *
 * Cette fonction parcourt récursivement un quadtree pour dessiner les contours des blocs
 * uniformes en modifiant les pixels correspondants dans une image (pixmap). Seuls les
 * contours des blocs uniformes sont tracés, laissant le contenu inchangé.
 *
 * @param quadtree Pointeur vers la structure du quadtree.
 * @param pixmap Tableau de pixels représentant l'image à modifier.
 * @param width Largeur de l'image en pixels.
 * @param nodeIndex Indice du nœud courant dans le quadtree.
 * @param startX Coordonnée X du coin supérieur gauche du bloc courant.
 * @param startY Coordonnée Y du coin supérieur gauche du bloc courant.
 * @param size Taille (largeur et hauteur) du bloc courant en pixels.
 *
 * @note Cette fonction est `static` et n'est accessible que dans le fichier `decompression.c`.
 * Les blocs uniformes sont identifiés par leur propriété `u == 1`.
 *       Les contours sont dessinés en noir (valeur de pixel = 0).
 */
static void draw_segmentation_grid(Quadtree* quadtree, unsigned char* pixmap, int width, int nodeIndex, int startX, int startY, int size) {
    // Vérification des paramètres
    if (!quadtree || !pixmap || width <= 0 || size <= 0 || nodeIndex < 0 || nodeIndex >= quadtree->size) {
        fprintf(stderr, "Erreur : Paramètres invalides pour draw_segmentation_grid\n");
        return;
    }

    Node* node = &quadtree->nodes[nodeIndex];

    // Si le nœud est uniforme, dessiner les contours uniquement
    if (node->u == 1 ) {
        for (int y = startY; y < startY + size; y++) {
            if (y == startY || y == startY + size - 1) { // Ligne haut et bas
                for (int x = startX; x < startX + size; x++) {
                    pixmap[y * width + x] = 0; // noir nc pour le contour
                }
            }
             else { // Colonnes gauche et droite
                pixmap[y * width + startX] = 0;
                pixmap[y * width + (startX + size - 1)] = 0;
            }
        }
        return;
    }
    

    // Si le nœud n'est pas uniforme, descendre dans les sous-blocs
    int halfSize = size / 2;
    int childIndex = 4 * nodeIndex + 1;

    // Appels récursifs pour les 4 sous-blocs
    draw_segmentation_grid(quadtree, pixmap, width, childIndex, startX, startY, halfSize); // Haut gauche
    draw_segmentation_grid(quadtree, pixmap, width, childIndex + 1, startX + halfSize, startY, halfSize); // Haut droit
    draw_segmentation_grid(quadtree, pixmap, width, childIndex + 3, startX, startY + halfSize, halfSize); // Bas gauche
    draw_segmentation_grid(quadtree, pixmap, width, childIndex + 2, startX + halfSize, startY + halfSize, halfSize); // Bas droit
}





/**
 * @brief Décodage d'un fichier QTC en une image PGM.
 *
 * Cette fonction lit un fichier compressé au format QTC, reconstruit un quadtree à partir
 * des données compressées, génère une image PGM, et peut également afficher une grille
 * de segmentation sur l'image si demandé.
 *
 * @param input_file Nom du fichier compressé au format QTC à lire.
 * @param output_file Nom du fichier PGM à générer à partir du quadtree.
 * @param display_grid Indicateur pour afficher une grille de segmentation (1 = oui, 0 = non).
 *
 * @note La fonction alloue dynamiquement de la mémoire pour le quadtree et le pixmap.
 *       Assurez-vous que la mémoire est libérée correctement à la fin.
 */
void decode_qtc_to_pgm(const char* input_file, const char* output_file, int display_grid){
    // Décoder le fichier QTC en un quadtree
    Quadtree* quadtree = decode_qtc(input_file);
    if (!quadtree) {
        fprintf(stderr, "Erreur : lors de décodage du fichier QTC.\n");
        return;
    }

    
    int taille_image = pow(2,quadtree->depth);
    
    // Allouer la mémoire pour le pixmap
    unsigned char* pixmap = (unsigned char*)malloc(taille_image * taille_image);
    if (!pixmap) {
        fprintf(stderr, "Erreur : Allocation mémoire échouée pour le pixmap.\n");
        free(quadtree->nodes);
        free(quadtree);
        return;
    }
    PGMImage* image = (PGMImage*)malloc(sizeof(PGMImage));
    if (!image) {
        fprintf(stderr, "Échec de l'allocation dynamique pour l'image\n");
        free(pixmap);
        return ;
    }
    image->width = pow(2,quadtree->depth);;
    image->height = pow(2,quadtree->depth);;
    image->max_gray = 255;
    image->pixmap = pixmap;

    // Reconstruire l'image à partir du quadtree
    reconstruct_pixmap(quadtree, pixmap, image->width, 0, 0, 0, image->width);    
    
    // Écrire l'image PGM reconstruite
    write_pgm_binary("Mypeng.512.pgm", pixmap, image->width, image->width);
    
    // Si la grille doit être affichée
    if (display_grid){
        // Mettre tout le fond en blanc
        for (int i = 0; i < image->width * image->width; i++) {
            pixmap[i] = 255 ; //  en blanc 
        }
        // Modifier le quadtréé pour la grille de segmentation
        draw_segmentation_grid(quadtree, pixmap, image->width, 0, 0,0, image->width);
        char modified_filename[100];

        char *dot = strrchr(output_file, '.'); // Trouver le dernier point
        if (dot) {
        size_t basename_length = dot - output_file;
        snprintf(modified_filename, sizeof(modified_filename), "%.*s_g%s", (int)basename_length, output_file, dot);
    } else {
        snprintf(modified_filename, sizeof(modified_filename), "%s_g", output_file);
    }
        write_pgm_binary(modified_filename, pixmap, image->width, image->width);
    }

    free(pixmap);
    free(quadtree->nodes);
    free(quadtree);
    free(image);

}

