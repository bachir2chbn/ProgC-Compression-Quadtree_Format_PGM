#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdio.h>
#define CHAR_BIT 8 // Constante standard pour la taille d'un octet
typedef struct {
    unsigned char buffer; // Buffer pour stocker les bits non consommés
    int bit_count;        // Nombre de bits disponibles dans le buffer
    FILE* file;           // Fichier à lire
} BitReader;

typedef unsigned char uchar;
typedef struct {
     uchar* ptr; // Pointeur vers l'octet courant
    size_t capa; // Nombre de bits disponibles dans l'octet courant
} BitStream;

int pushbits(BitStream* stream, unsigned int bits, size_t nbit);
void write_bits(FILE* file, unsigned int bits, int bit_count, unsigned char* bit_buffer, int* buffer_count);
void flush_bitstream(FILE* file, BitStream* stream);
// unsigned int read_bits(BitReader* reader, int bit_count) ;
#endif
