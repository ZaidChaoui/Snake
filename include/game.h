#ifndef GAME_H
#define GAME_H


#include "snake.h"

#define LARGEUR  25
#define HAUTEUR  13


#define LONGUEUR_VICTOIRE 30

typedef enum {
    EN_COURS,
    VICTOIRE,
    DEFAITE,
    QUITTER_PARTIE
} EtatPartie;

typedef struct {
    Serpent *serpent;   
    int pomme_x;        
    int pomme_y;
    int score;          
    EtatPartie etat;    
} Jeu;

void jeu_nouvelle_partie(void);

void jeu_charger_partie(void);

#endif
