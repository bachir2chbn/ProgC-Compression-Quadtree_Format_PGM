/**
 * @file decompression.h
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Declarations des fonctions de decompression de fichiers QTC en images PGM.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier contient le prototype de la fonction principale de decodage
 * qui reconstruit une image PGM a partir d'un fichier compresse QTC.
 */

#ifndef DECOMPRESSION_H
#define DECOMPRESSION_H
// #include <stdio.h>
#include "quadtree.h"

void decode_qtc_to_pgm(const char* input_file, const char* output_file, int display_grid);

#endif
