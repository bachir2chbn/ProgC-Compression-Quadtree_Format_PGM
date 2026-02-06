/**
 * @file file_utile.c
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Implementation des fonctions utilitaires pour la manipulation de bits.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier implemente les fonctions d'ecriture et de lecture de bits
 * dans des fichiers binaires, utilisees par les modules de compression
 * et de decompression.
 */

#include "file_utile.h"

/**
 * @brief Écrit un nombre spécifié de bits dans un fichier.
 *
 * Cette fonction gère l'écriture de bits dans un fichier en utilisant un buffer 
 * pour stocker temporairement les bits non alignés sur un octet.
 *
 * @param file Pointeur vers le fichier dans lequel écrire les bits.
 * @param bits Valeur contenant les bits à écrire.
 * @param bit_count Nombre de bits à écrire à partir de `bits`.
 * @param bit_buffer Pointeur vers un buffer temporaire pour stocker les bits partiels.
 * @param buffer_count Pointeur vers un compteur indiquant le nombre de bits actuellement dans le buffer.
 *
 * @note Le buffer est vidé automatiquement dans le fichier lorsque 8 bits sont remplis.
 *       Assurez-vous de vider le buffer final manuellement après l'utilisation.
 */
void write_bits(FILE* file, unsigned int bits, int bit_count, unsigned char* bit_buffer, int* buffer_count) {
    while (bit_count > 0) {
        int space = 8 - *buffer_count; // Espace restant dans le buffer
        if (bit_count >= space) {
            // Ajouter les bits nécessaires pour remplir le buffer
            *bit_buffer |= (bits >> (bit_count - space)) & ((1 << space) - 1);
            fputc(*bit_buffer, file); // Écrire le buffer rempli dans le fichier
            *bit_buffer = 0;          // Réinitialiser le buffer
            *buffer_count = 0;        // Réinitialiser le compteur
            bit_count -= space;       // Réduire les bits écrits
        } else {
            // Ajouter les bits restants dans le buffer
            *bit_buffer |= (bits & ((1 << bit_count) - 1)) << (space - bit_count);
            *buffer_count += bit_count; // Mettre à jour le compteur de bits
            bit_count = 0;
        }
    }
}


// Fonction pour lire les bits depuis un fichier
/**
 * @brief Lit un nombre spécifié de bits depuis un fichier.
 *
 * Cette fonction lit les bits d'un fichier, un octet à la fois, en utilisant un buffer
 * pour stocker les bits non alignés sur un octet. Les bits sont extraits les uns après les autres.
 *
 * @param file Pointeur vers le fichier depuis lequel lire les bits.
 * @param bit_count Nombre de bits à lire.
 * @param buffer Pointeur vers un buffer temporaire pour les bits partiellement lus.
 * @param buffer_count Pointeur vers un compteur indiquant le nombre de bits actuellement dans le buffer.
 *
 * @return unsigned char Valeur contenant les bits lus.
 *
 * @note Cette fonction suppose que le fichier est ouvert en mode binaire.
 *       Si `bit_count` dépasse le nombre de bits disponibles dans le fichier, le comportement peut être imprévisible.
 */
unsigned char read_bits(FILE* file, int bit_count, unsigned char* buffer, int* buffer_count) {
    unsigned char value = 0;
    for (int i = 0; i < bit_count; i++) {
        if (*buffer_count == 0) {
            *buffer = fgetc(file);
            *buffer_count = 8;
        }

        value = (value << 1) | ((*buffer >> (*buffer_count - 1)) & 1);
        (*buffer_count)--;
    }
    return value;
}

