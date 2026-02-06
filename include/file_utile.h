/**
 * @file file_utile.h
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Declarations des fonctions utilitaires pour la manipulation de bits dans les fichiers.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier contient les prototypes des fonctions d'ecriture et de lecture
 * de bits utilises lors de la compression et decompression des fichiers QTC.
 */

#ifndef FILE_UTILS_H
#define FILE_UTILS_H
#include <stdio.h>


void write_bits(FILE* file, unsigned int bits, int bit_count, unsigned char* bit_buffer, int* buffer_count);
unsigned char read_bits(FILE* file, int bit_count, unsigned char* buffer, int* buffer_count);
#endif
