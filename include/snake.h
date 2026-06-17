#ifndef SNAKE_H
#define SNAKE_H

/*
 * Le corps du serpent est represente par une LISTE DOUBLEMENT CHAINEE.
 * - On ajoute toujours la nouvelle tete en debut de liste  -> O(1)
 * - On retire toujours la queue en fin de liste            -> O(1)
 * Chaque segment est alloue dynamiquement (Heap) avec malloc.
 */

/* Les 4 directions possibles du serpent */
typedef enum {
    DIR_HAUT,
    DIR_BAS,
    DIR_GAUCHE,
    DIR_DROITE
} Direction;

/* Un segment du corps : une case (x, y) + chainage avant/arriere */
typedef struct Segment {
    int x;
    int y;
    struct Segment *suivant;
    struct Segment *precedent;
} Segment;

/* Le serpent : pointeurs sur la tete et la queue + longueur */
typedef struct {
    Segment *tete;
    Segment *queue;
    int longueur;
    Direction direction;
} Serpent;

/* Cree un serpent de longueur 1 a la position (x, y). Retourne NULL si echec. */
Serpent *serpent_creer(int x, int y, Direction dir);

/* Ajoute une nouvelle tete a la position (x, y). Retourne 1 si OK, 0 si echec. */
int serpent_ajouter_tete(Serpent *s, int x, int y);

/* Retire le dernier segment (la queue) et libere sa memoire. */
void serpent_retirer_queue(Serpent *s);

/* Renvoie 1 si la case (x, y) est occupee par un segment du serpent. */
int serpent_contient(const Serpent *s, int x, int y);

/* Libere toute la memoire du serpent. */
void serpent_liberer(Serpent *s);

#endif /* SNAKE_H */
