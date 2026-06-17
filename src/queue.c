//Implementation de la file (FIFO) des inputs clavier.
#include <stdlib.h>
#include "queue.h"

/* Une file vide a ses deux pointeurs a NULL. */
void file_init(File *f)
{
    f->debut = NULL;
    f->fin = NULL;
}

int file_est_vide(const File *f)
{
    return (f->debut == NULL);
}

/* On ajoute toujours a la fin (entree de la file). */
int file_enfiler(File *f, Direction dir)
{
    NoeudFile *noeud = (NoeudFile *)malloc(sizeof(NoeudFile));
    if (noeud == NULL) {
        return 0;
    }

    noeud->dir = dir;
    noeud->suivant = NULL;

    if (f->fin == NULL) {
        /* File vide : le noeud est a la fois debut et fin. */
        f->debut = noeud;
        f->fin = noeud;
    } else {
        f->fin->suivant = noeud;
        f->fin = noeud;
    }
    return 1;
}

/* On retire toujours au debut (sortie de la file). */
int file_defiler(File *f, Direction *dir)
{
    if (file_est_vide(f)) {
        return 0;
    }

    NoeudFile *premier = f->debut;
    *dir = premier->dir;

    f->debut = premier->suivant;
    if (f->debut == NULL) {
        /* La file devient vide. */
        f->fin = NULL;
    }

    free(premier);
    return 1;
}

/* Libere tous les maillons restants. */
void file_vider(File *f)
{
    Direction poubelle;
    while (file_defiler(f, &poubelle)) {
        /* file_defiler libere chaque noeud */
    }
}
