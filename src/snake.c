
//Implementation de la liste doublement chainee du corps du serpent.
#include <stdlib.h>
#include "snake.h"

/* Cree un serpent d'un seul segment a la position (x, y). */
Serpent *serpent_creer(int x, int y, Direction dir)
{
    Serpent *s = (Serpent *)malloc(sizeof(Serpent));
    if (s == NULL) {
        return NULL;
    }

    Segment *premier = (Segment *)malloc(sizeof(Segment));
    if (premier == NULL) {
        free(s);
        return NULL;
    }
    premier->x = x;
    premier->y = y;
    premier->suivant = NULL;
    premier->precedent = NULL;

    s->tete = premier;
    s->queue = premier;
    s->longueur = 1;
    s->direction = dir;

    return s;
}

/* Ajoute une nouvelle tete : elle devient le premier element de la liste. */
int serpent_ajouter_tete(Serpent *s, int x, int y)
{
    Segment *nouveau = (Segment *)malloc(sizeof(Segment));
    if (nouveau == NULL) {
        return 0;
    }

    nouveau->x = x;
    nouveau->y = y;
    nouveau->precedent = NULL;
    nouveau->suivant = s->tete;

    if (s->tete != NULL) {
        s->tete->precedent = nouveau;
    }
    s->tete = nouveau;

    /* Si la liste etait vide, le nouveau segment est aussi la queue. */
    if (s->queue == NULL) {
        s->queue = nouveau;
    }

    s->longueur++;
    return 1;
}

/* Retire le dernier segment (queue) et libere sa memoire. */
void serpent_retirer_queue(Serpent *s)
{
    if (s == NULL || s->queue == NULL) {
        return;
    }

    Segment *ancienne_queue = s->queue;

    if (ancienne_queue->precedent != NULL) {
        ancienne_queue->precedent->suivant = NULL;
        s->queue = ancienne_queue->precedent;
    } else {
        /* Il n'y avait qu'un seul segment. */
        s->tete = NULL;
        s->queue = NULL;
    }

    free(ancienne_queue);
    s->longueur--;
}

/* Parcourt la liste pour savoir si (x, y) appartient au serpent. */
int serpent_contient(const Serpent *s, int x, int y)
{
    const Segment *courant = s->tete;
    while (courant != NULL) {
        if (courant->x == x && courant->y == y) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

/* Libere chaque segment puis la structure Serpent elle-meme. */
void serpent_liberer(Serpent *s)
{
    if (s == NULL) {
        return;
    }

    Segment *courant = s->tete;
    while (courant != NULL) {
        Segment *a_liberer = courant;
        courant = courant->suivant;
        free(a_liberer);
    }

    free(s);
}
