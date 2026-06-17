#ifndef INPUT_H
#define INPUT_H

/* Prepare le terminal (mode raw sous Linux, rien de special sous Windows). */
void input_init(void);

/* Restaure le terminal dans son etat normal a la fin du jeu. */
void input_restaurer(void);

/* Renvoie 1 si une touche est disponible, 0 sinon (non bloquant). */
int input_touche_dispo(void);

/* Lit et renvoie une touche (code ASCII). A appeler apres input_touche_dispo. */
int input_lire_touche(void);

/* Met le programme en pause pendant 'ms' millisecondes. */
void input_attendre_ms(int ms);

/* Efface l'ecran du terminal. */
void input_effacer_ecran(void);

/* Place le curseur en haut a gauche (pour redessiner sans clignotement). */
void input_curseur_accueil(void);

#endif /* INPUT_H */
