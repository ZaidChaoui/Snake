#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "menu.h"
#include "game.h"

int main(void)
{
    int choix;

    /* On initialise le generateur aleatoire (pour la pomme). */
    srand((unsigned int)time(NULL));

    do {
        choix = menu_afficher_principal();

        switch (choix) {
            case 1:
                jeu_nouvelle_partie();
                break;
            case 2:
                jeu_charger_partie();
                break;
            case 3:
                menu_afficher_scores();
                break;
            case 4:
                printf("\nAu revoir !\n");
                break;
            default:
                printf("\nChoix invalide, reessayez.\n");
                break;
        }
    } while (choix != 4);

    return 0;
}
