#include <stdio.h>
#include <string.h>
#include "files.h"
#include "snake.h"

#define FICHIER_SAUVEGARDE "sauvegarde.txt"
#define FICHIER_SCORES     "scores.txt"

int fichier_sauvegarder_partie(const Jeu *jeu)
{
    FILE *f = fopen(FICHIER_SAUVEGARDE, "w");
    if (f == NULL) {
        return 0;
    }

    const Serpent *s = jeu->serpent;

    /* En-tete : infos generales de la partie. */
    fprintf(f, "%d %d %d %d %d\n",
            jeu->score,
            (int)s->direction,
            jeu->pomme_x,
            jeu->pomme_y,
            s->longueur);

    /* Corps : on parcourt de la queue vers la tete. */
    const Segment *seg = s->queue;
    while (seg != NULL) {
        fprintf(f, "%d %d\n", seg->x, seg->y);
        seg = seg->precedent;
    }

    fclose(f);
    return 1;
}

int fichier_charger_partie(Jeu *jeu)
{
    FILE *f = fopen(FICHIER_SAUVEGARDE, "r");
    if (f == NULL) {
        return 0;
    }

    int score, dir, pomme_x, pomme_y, longueur;
    if (fscanf(f, "%d %d %d %d %d", &score, &dir, &pomme_x, &pomme_y, &longueur) != 5) {
        fclose(f);
        return 0;
    }

    if (longueur < 1) {
        fclose(f);
        return 0;
    }

    /* Premier segment lu = la queue. */
    int x, y;
    if (fscanf(f, "%d %d", &x, &y) != 2) {
        fclose(f);
        return 0;
    }

    Serpent *s = serpent_creer(x, y, (Direction)dir);
    if (s == NULL) {
        fclose(f);
        return 0;
    }

    /* Segments suivants : on les ajoute en tete pour garder l'ordre. */
    int i;
    for (i = 1; i < longueur; i++) {
        if (fscanf(f, "%d %d", &x, &y) != 2) {
            serpent_liberer(s);
            fclose(f);
            return 0;
        }
        if (!serpent_ajouter_tete(s, x, y)) {
            serpent_liberer(s);
            fclose(f);
            return 0;
        }
    }

    fclose(f);

    jeu->serpent = s;
    jeu->score = score;
    jeu->pomme_x = pomme_x;
    jeu->pomme_y = pomme_y;
    jeu->etat = EN_COURS;
    return 1;
}

int fichier_sauvegarde_existe(void)
{
    FILE *f = fopen(FICHIER_SAUVEGARDE, "r");
    if (f != NULL) {
        fclose(f);
        return 1;
    }
    return 0;
}

int fichier_lire_scores(Score scores[], int taille_max)
{
    FILE *f = fopen(FICHIER_SCORES, "r");
    if (f == NULL) {
        return 0; /* pas encore de fichier : 0 score */
    }

    int n = 0;
    while (n < taille_max &&
           fscanf(f, "%31s %d", scores[n].nom, &scores[n].score) == 2) {
        n++;
    }

    fclose(f);
    return n;
}

int fichier_ajouter_score(const char *nom, int score)
{
    Score scores[NB_SCORES_MAX + 1];

    /* On lit les scores existants. */
    int n = fichier_lire_scores(scores, NB_SCORES_MAX);

    /* On ajoute le nouveau score a la fin. */
    strncpy(scores[n].nom, nom, sizeof(scores[n].nom) - 1);
    scores[n].nom[sizeof(scores[n].nom) - 1] = '\0';
    scores[n].score = score;
    n++;

    /* Tri decroissant simple (tri par insertion). */
    int i, j;
    for (i = 1; i < n; i++) {
        Score tmp = scores[i];
        j = i - 1;
        while (j >= 0 && scores[j].score < tmp.score) {
            scores[j + 1] = scores[j];
            j--;
        }
        scores[j + 1] = tmp;
    }

    /* On ne garde que les NB_SCORES_MAX meilleurs. */
    if (n > NB_SCORES_MAX) {
        n = NB_SCORES_MAX;
    }

    /* Reecriture du fichier. */
    FILE *f = fopen(FICHIER_SCORES, "w");
    if (f == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%s %d\n", scores[i].nom, scores[i].score);
    }
    fclose(f);

    /* Le score entre-t-il dans le top ? (il est classe si meilleur que le dernier garde) */
    for (i = 0; i < n; i++) {
        if (scores[i].score == score) {
            return 1;
        }
    }
    return 0;
}
