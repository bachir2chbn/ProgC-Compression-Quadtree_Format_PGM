
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "file_utile.h"


int pushbits(BitStream* stream, unsigned int bits, size_t nbit) {
    size_t total_written = 0;

    while (nbit > 0) {
        if (stream->capa == 0) {
            stream->ptr++;       // Passe au prochain octet
            stream->capa = CHAR_BIT; // Capacité maximale
        }

        size_t bits_to_write = (nbit < stream->capa) ? nbit : stream->capa;
        unsigned int aligned_bits = (bits >> (nbit - bits_to_write)) & ((1 << bits_to_write) - 1);

        *(stream->ptr) |= aligned_bits << (stream->capa - bits_to_write);
        nbit -= bits_to_write;
        stream->capa -= bits_to_write;
        total_written += bits_to_write;
    }

    return total_written;
} 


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
void flush_bitstream(FILE* file, BitStream* stream) {
    // Si des bits sont encore dans le buffer, les écrire avec des bits de padding
    if (stream->capa < CHAR_BIT) {
        fputc(*(stream->ptr), file); // Écrit le dernier octet partiellement rempli
        *(stream->ptr) = 0;         // Réinitialise le buffer
        stream->capa = CHAR_BIT;    // Réinitialise la capacité
    }
}

// void write_bits(FILE* file, unsigned int bits, int bit_count, unsigned char* bit_buffer, int* buffer_count) {
//     while (bit_count > 0) {
//         int space = 8 - *buffer_count; // Espace restant dans le buffer
//         if (bit_count >= space) {
//             // Ajouter les bits nécessaires pour remplir le buffer
//             *bit_buffer |= (bits >> (bit_count - space)) & ((1 << space) - 1);
//             fputc(*bit_buffer, file); // Écrire le buffer rempli dans le fichier
//             *bit_buffer = 0;          // Réinitialiser le buffer
//             *buffer_count = 0;        // Réinitialiser le compteur
//             bit_count -= space;       // Réduire les bits écrits
//         } else {
//             // Ajouter les bits restants dans le buffer
//             *bit_buffer |= (bits & ((1 << bit_count) - 1)) << (space - bit_count);
//             *buffer_count += bit_count; // Mettre à jour le compteur de bits
//             bit_count = 0;
//         }
//     }
// }

// #include <stdio.h>
// #include <stdint.h>

// unsigned int read_bits(BitReader* reader, int bit_count) {
//     unsigned int result = 0;

//     while (bit_count > 0) {
//         // Si le buffer est vide, lire un nouvel octet
//         if (reader->bit_count == 0) {
//             int byte = fgetc(reader->file);
//             if (byte == EOF) {
//                 fprintf(stderr, "Erreur : fin du fichier atteinte\n");
//                 return 0;
//             }
//             reader->buffer = (unsigned char)byte;
//             reader->bit_count = 8;
//         }
        
//         // Nombre de bits disponibles dans le buffer
//         int bits_available = reader->bit_count;

//         // Nombre de bits à lire lors de cette itération
//         int bits_to_read = (bit_count < bits_available) ? bit_count : bits_available;

//         // Décalage pour extraire les bits nécessaires
//         result <<= bits_to_read;
//         result |= (reader->buffer >> (bits_available - bits_to_read)) & ((1 << bits_to_read) - 1);

//         // Mettre à jour le buffer et les compteurs
//         reader->bit_count -= bits_to_read;
//         bit_count -= bits_to_read;

//         // Masquer les bits déjà lus
//         reader->buffer &= (1 << reader->bit_count) - 1;
//     }

//     return result;
// }

