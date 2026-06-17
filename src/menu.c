#include <stdio.h>
#include "menu.h"
#include "files.h"
#include "input.h"

int menu_afficher_principal(void)
{
    int choix = 0;

    input_effacer_ecran();
    printf("===================================\n");
    printf("        JEU DU SERPENT (SNAKE)     \n");
    printf("===================================\n\n");
    printf("  1. Jouer (nouvelle partie)\n");
    printf("  2. Charger une partie\n");
    printf("  3. Meilleurs scores\n");
    printf("  4. Quitter\n\n");
    printf("Votre choix : ");

    /* Si la lecture echoue (ex: Ctrl+D), on renvoie 4 (Quitter). */
    if (scanf("%d", &choix) != 1) {
        return 4;
    }
    return choix;
}

void menu_afficher_scores(void)
{
    Score scores[NB_SCORES_MAX];
    int n = fichier_lire_scores(scores, NB_SCORES_MAX);

    input_effacer_ecran();
    printf("========== MEILLEURS SCORES ==========\n\n");

    if (n == 0) {
        printf("  Aucun score enregistre pour l'instant.\n");
    } else {
        int i;
        for (i = 0; i < n; i++) {
            printf("  %d. %-20s %d\n", i + 1, scores[i].nom, scores[i].score);
        }
    }

    printf("\nAppuyez sur Entree pour revenir au menu...");
    /* On vide le tampon puis on attend Entree. */
    while (getchar() != '\n') { /* vide les caracteres restants */ }
    getchar();
}
