#ifndef QUEUE_H
#define QUEUE_H

#include "snake.h"  /* pour le type Direction */

/* Un maillon de la file : une direction + le maillon suivant. */
typedef struct NoeudFile {
    Direction dir;
    struct NoeudFile *suivant;
} NoeudFile;

/* La file : pointeur sur le debut (sortie) et la fin (entree). */
typedef struct {
    NoeudFile *debut;
    NoeudFile *fin;
} File;

/* Initialise une file vide. */
void file_init(File *f);

/* Renvoie 1 si la file est vide, 0 sinon. */
int file_est_vide(const File *f);

/* Ajoute une direction a la fin de la file. Retourne 1 si OK, 0 si echec. */
int file_enfiler(File *f, Direction dir);

int file_defiler(File *f, Direction *dir);

/* Vide la file et libere toute sa memoire. */
void file_vider(File *f);

#endif /* QUEUE_H */
