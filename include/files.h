#ifndef FILES_H
#define FILES_H

#include "game.h"

/* Nombre maximum de scores conserves dans le tableau des records. */
#define NB_SCORES_MAX 5

/* Un score : un pseudo + la valeur. */
typedef struct {
    char nom[32];
    int score;
} Score;

/* Ecrit l'etat de la partie dans le fichier de sauvegarde.
 * Retourne 1 si OK, 0 en cas d'erreur. */
int fichier_sauvegarder_partie(const Jeu *jeu);

/* Charge une partie depuis le fichier de sauvegarde dans *jeu.
 * Le serpent est alloue dynamiquement. Retourne 1 si OK, 0 si echec. */
int fichier_charger_partie(Jeu *jeu);

/* Renvoie 1 si un fichier de sauvegarde existe, 0 sinon. */
int fichier_sauvegarde_existe(void);

/* Lit le tableau des scores dans 'scores'. Retourne le nombre lu. */
int fichier_lire_scores(Score scores[], int taille_max);

/* Ajoute un score, garde le top NB_SCORES_MAX et reecrit le fichier.
 * Retourne 1 si le score entre dans le classement, 0 sinon. */
int fichier_ajouter_score(const char *nom, int score);

#endif /* FILES_H */
