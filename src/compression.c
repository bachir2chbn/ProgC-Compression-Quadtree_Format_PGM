#include <time.h>
#include <math.h>
#include <stdio.h>

#include "compression.h"
#include "file_utile.h"

void write_quadtree_compressed(const char* filename, Quadtree* quadtree,int tailleO) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier de sortie");
        return;
    }
    // Variables pour la gestion des bits
    unsigned char bit_buffer = 0;
    int buffer_count = 0;
    int count =0;

    fprintf(file, "Q1\n"); // Code d'identification
    // Obtenir la date et l'heure actuelles
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);
    // Buffer pour stocker la date formatée
    char date_buffer[50];
    // je Formate la date 
    strftime(date_buffer, sizeof(date_buffer), "# %a %b %d %H:%M:%S %Y\n", local_time);
    fprintf(file, "%s", date_buffer);

    fprintf(file,"# compression rate 00.00%\n");
    write_bits(file,quadtree->depth,8,&bit_buffer,&buffer_count);
    // 2. Écriture des données des nœuds
    for (int i = 0; i < quadtree->size; i++) {
        Node node = quadtree->nodes[i];
        if (quadtree->nodes[get_parent_index(i)].u ==1){
            continue;
        }
        if(is_fourth_child(i) && i>0){
            if(node.feuille == 1){
                continue;
            }
            if(quadtree->nodes[i].e==0){
                write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
                write_bits(file, node.u, 1, &bit_buffer, &buffer_count);
                count += 3;
                continue;
            }
            else{
                write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
                count += 2;
                continue;
            }
        }
        // Écrire la moyenne
        write_bits(file, node.m, 8, &bit_buffer, &buffer_count);
        count += 8;
        if (node.feuille == 1){
            continue;
        }
        if(quadtree->nodes[i].e==0 ){
                write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
                write_bits(file, node.u, 1, &bit_buffer, &buffer_count);
                count += 3;
                continue;
            }
            else{
                write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
                count +=2;
                continue;
            }         
        // Écrire \( e \) et \( u \) seulement si ce n’est pas une feuille
        if (node.feuille == 0) {          
            write_bits(file, node.e, 2, &bit_buffer, &buffer_count);
            count += 2;
        }
    }
    // Vider le buffer si nécessaire
    if (buffer_count > 0) {
        fputc(bit_buffer, file);
    }
    if(count % 8 == 0){
        count +=0 ;
    } 
    else{
        count+= 8 - count % 8;
    }   
    int tailleOB = tailleO * tailleO * 8;
    float taux = (float)count / tailleOB *100  ;
    
    fseek(file, 0, SEEK_SET);
    
    fprintf(file, "Q1\n"); // Code d'identification
    // Date et heure actuelles
    
    // strftime(date_buffer, sizeof(date_buffer), "# %a %b %d %H:%M:%S %Y\n", local_time);
    fprintf(file, "%s", date_buffer);
    fprintf(file,"# compression rate %2.2f%\n", taux);

    fclose(file);
    printf("Données compressées écrites dans %s\n", filename);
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
