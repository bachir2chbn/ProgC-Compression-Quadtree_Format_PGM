/**
 * @file compression.h
 * @author CHIBANE Boualem (bachir2chbn)
 * @brief Declarations des fonctions de compression d'images PGM en format QTC.
 * @version 1.0
 * @date 2024
 *
 * Ce fichier contient le prototype de la fonction principale d'encodage
 * qui compresse une image PGM en fichier QTC a l'aide d'un quadtree.
 */

#ifndef COMPRESSION_H
#define COMPRESSION_H
#include "quadtree.h"


void encode_pgm_to_qtc(const char* input_file, const char* output_file, double alpha);

#endif
