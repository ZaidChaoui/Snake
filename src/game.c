
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "queue.h"
#include "input.h"
#include "files.h"

#define VITESSE_MS 60
#define VITESSE_VERT_MS (VITESSE_MS * 2)


static void placer_pomme(Jeu *jeu)
{
    int x, y;
    do {
        x = rand() % LARGEUR;
        y = rand() % HAUTEUR;
    } while (serpent_contient(jeu->serpent, x, y));

    jeu->pomme_x = x;
    jeu->pomme_y = y;
}

static void afficher(const Jeu *jeu)
{
    char grille[HAUTEUR][LARGEUR];
    char buffer[2048];
    int i, j, p = 0;

    for (i = 0; i < HAUTEUR; i++) {
        for (j = 0; j < LARGEUR; j++) {
            grille[i][j] = ' ';
        }
    }

    const Segment *seg = jeu->serpent->tete;
    while (seg != NULL) {
        if (seg->y >= 0 && seg->y < HAUTEUR && seg->x >= 0 && seg->x < LARGEUR) {
            grille[seg->y][seg->x] = (seg == jeu->serpent->tete) ? 'O' : 'o';
        }
        seg = seg->suivant;
    }

    grille[jeu->pomme_y][jeu->pomme_x] = '*';

    buffer[p++] = '\033';
    buffer[p++] = '[';
    buffer[p++] = 'H';

    for (j = 0; j < LARGEUR + 2; j++) {
        buffer[p++] = '#';
    }
    buffer[p++] = '\n';

    for (i = 0; i < HAUTEUR; i++) {
        buffer[p++] = '#';
        for (j = 0; j < LARGEUR; j++) {
            buffer[p++] = grille[i][j];
        }
        buffer[p++] = '#';
        buffer[p++] = '\n';
    }

    
    for (j = 0; j < LARGEUR + 2; j++) {
        buffer[p++] = '#';
    }
    buffer[p++] = '\n';

    buffer[p] = '\0';

    fputs(buffer, stdout);

    printf("Score : %d   Longueur : %d / %d        \n",
           jeu->score, jeu->serpent->longueur, LONGUEUR_VICTOIRE);
    printf("Fleches ou ZQSD = bouger   p = sauver+quitter   Echap = quitter\n");
    fflush(stdout);
}

static int directions_opposees(Direction a, Direction b)
{
    return (a == DIR_HAUT   && b == DIR_BAS)   ||
           (a == DIR_BAS    && b == DIR_HAUT)  ||
           (a == DIR_GAUCHE && b == DIR_DROITE)||
           (a == DIR_DROITE && b == DIR_GAUCHE);
}

static int lire_action(void)
{
    int c = input_lire_touche();

    /* Sequence des fleches sous Linux/Mac : ESC '[' lettre */
    if (c == 27) {
        if (input_touche_dispo()) {
            input_lire_touche();           /* on ignore le '[' */
            int code = input_lire_touche();
            switch (code) {
                case 'A': return 'U';
                case 'B': return 'D';
                case 'C': return 'R';
                case 'D': return 'L';
                default:  return 0;
            }
        }
        return 'Q';
    }

    /* Sequence des fleches sous Windows : prefixe 0 ou 224 puis code */
    if (c == 0 || c == 224) {
        int code = input_lire_touche();
        switch (code) {
            case 72: return 'U';
            case 80: return 'D';
            case 75: return 'L';
            case 77: return 'R';
            default: return 0;
        }
    }
}



static Direction action_vers_direction(int action)
{
    switch (action) {
        case 'U': return DIR_HAUT;
        case 'D': return DIR_BAS;
        case 'L': return DIR_GAUCHE;
        default:  return DIR_DROITE; /* 'R' */
    }
}


static void traiter_entrees(Jeu *jeu, File *file)
{
    int max_lectures = 16;

    while (input_touche_dispo() && max_lectures-- > 0) {
        int action = lire_action();

        if (action == 'S') {
            fichier_sauvegarder_partie(jeu);
            jeu->etat = QUITTER_PARTIE;
            return;
        } else if (action == 'Q') {
            jeu->etat = QUITTER_PARTIE;
            return;
        } else if (action == 'U' || action == 'D' ||
                   action == 'L' || action == 'R') {
            file_enfiler(file, action_vers_direction(action));
        }
    }
}

static void appliquer_direction(Jeu *jeu, File *file)
{
    Direction d;
    while (file_defiler(file, &d)) {
        if (!directions_opposees(d, jeu->serpent->direction) &&
            d != jeu->serpent->direction) {
            jeu->serpent->direction = d;
            return;
        }
    }
}

static void avancer(Jeu *jeu)
{
    Segment *tete = jeu->serpent->tete;
    int nx = tete->x;
    int ny = tete->y;

    switch (jeu->serpent->direction) {
        case DIR_HAUT:   ny--; break;
        case DIR_BAS:    ny++; break;
        case DIR_GAUCHE: nx--; break;
        case DIR_DROITE: nx++; break;
    }

    if (nx < 0 || nx >= LARGEUR || ny < 0 || ny >= HAUTEUR) {
        jeu->etat = DEFAITE;
        return;
    }

    if (serpent_contient(jeu->serpent, nx, ny)) {
        jeu->etat = DEFAITE;
        return;
    }
    if (!serpent_ajouter_tete(jeu->serpent, nx, ny)) {
        jeu->etat = DEFAITE; /* plus de memoire : on arrete proprement */
        return;
    }

    if (nx == jeu->pomme_x && ny == jeu->pomme_y) {
        jeu->score += 10;
        if (jeu->serpent->longueur >= LONGUEUR_VICTOIRE) {
            jeu->etat = VICTOIRE;
            return;
        }
        placer_pomme(jeu);
    } else {
        serpent_retirer_queue(jeu->serpent);
    }
}

/* Boucle principale d'une partie. Le serpent et la pomme sont deja prets. */
static void boucle_jeu(Jeu *jeu)
{
    File file;
    file_init(&file);

    input_init();              /* terminal en mode raw (+ ANSI sous Windows) */
    input_effacer_ecran();
    printf("\033[?25l");       /* on cache le curseur pendant la partie */
    fflush(stdout);

    while (jeu->etat == EN_COURS) {
        traiter_entrees(jeu, &file);
        if (jeu->etat != EN_COURS) {
            break;
        }
        appliquer_direction(jeu, &file);
        avancer(jeu);
        afficher(jeu);

        /* Delai plus long en vertical pour une vitesse visuelle equilibree. */
        if (jeu->serpent->direction == DIR_HAUT ||
            jeu->serpent->direction == DIR_BAS) {
            input_attendre_ms(VITESSE_VERT_MS);
        } else {
            input_attendre_ms(VITESSE_MS);
        }
    }

    printf("\033[?25h");       /* on reaffiche le curseur */
    fflush(stdout);

    file_vider(&file);   /* on libere les inputs en attente */
    input_restaurer();   /* terminal en mode normal */
}

/* Demande un pseudo et enregistre le score si la partie est terminee. */
static void enregistrer_score(const Jeu *jeu)
{
    char nom[32];

    printf("\nEntrez votre pseudo : ");
    if (scanf("%31s", nom) == 1) {
        if (fichier_ajouter_score(nom, jeu->score)) {
            printf("Bravo, vous entrez dans le top %d !\n", NB_SCORES_MAX);
        }
    }
}

/* Affiche le message de fin et gere le score, puis nettoie la memoire. */
static void terminer_partie(Jeu *jeu)
{
    if (jeu->etat == VICTOIRE) {
        printf("\n*** VICTOIRE ! Score final : %d ***\n", jeu->score);
        enregistrer_score(jeu);
        remove("sauvegarde.txt"); /* la partie est finie : on supprime la sauvegarde */
    } else if (jeu->etat == DEFAITE) {
        printf("\n*** PERDU ! Score final : %d ***\n", jeu->score);
        enregistrer_score(jeu);
        remove("sauvegarde.txt");
    } else {
        /* QUITTER_PARTIE : on ne fait rien de special. */
        printf("\nPartie quittee.\n");
    }

    serpent_liberer(jeu->serpent);
    jeu->serpent = NULL;

    printf("Appuyez sur Entree pour continuer...");
    while (getchar() != '\n') { /* vide le tampon */ }
    getchar();
}

void jeu_nouvelle_partie(void)
{
    Jeu jeu;

    /* Serpent au centre, qui va vers la droite. */
    jeu.serpent = serpent_creer(LARGEUR / 2, HAUTEUR / 2, DIR_DROITE);
    if (jeu.serpent == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return;
    }

    jeu.score = 0;
    jeu.etat = EN_COURS;
    placer_pomme(&jeu);

    boucle_jeu(&jeu);
    terminer_partie(&jeu);
}

void jeu_charger_partie(void)
{
    Jeu jeu;

    if (!fichier_charger_partie(&jeu)) {
        printf("\nAucune partie sauvegardee a charger.\n");
        printf("Appuyez sur Entree pour continuer...");
        while (getchar() != '\n') { /* vide le tampon */ }
        getchar();
        return;
    }

    boucle_jeu(&jeu);
    terminer_partie(&jeu);
}
