/*
 * input.c
 * -------
 * Implementation portable du clavier et de l'affichage.
 */

#include <stdio.h>
#include "input.h"

#ifdef _WIN32
/* ===================== Version WINDOWS ===================== */
#include <conio.h>
#include <windows.h>

/* Constante parfois absente des vieux en-tetes : on la definit au besoin. */
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

void input_init(void)
{
    /* On active l'interpretation des codes ANSI (\033[...]) dans la
       console Windows : sans cela les sequences s'afficheraient en clair
       et l'ecran clignoterait / defilerait. */
    HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(sortie, &mode)) {
        SetConsoleMode(sortie, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

void input_restaurer(void)
{
    /* Rien de special a faire sous Windows. */
}

int input_touche_dispo(void)
{
    return _kbhit();
}

int input_lire_touche(void)
{
    return _getch();
}

void input_attendre_ms(int ms)
{
    Sleep(ms);
}

#else
/* ===================== Version LINUX / MAC ===================== */
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>

/* On garde l'ancienne configuration du terminal pour la restaurer a la fin. */
static struct termios ancienne_config;

void input_init(void)
{
    struct termios nouvelle_config;

    tcgetattr(STDIN_FILENO, &ancienne_config);
    nouvelle_config = ancienne_config;

    /* Mode raw : on desactive le mode canonique (ICANON) et l'echo. */
    nouvelle_config.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &nouvelle_config);
}

void input_restaurer(void)
{
    /* On remet le terminal comme avant. */
    tcsetattr(STDIN_FILENO, TCSANOW, &ancienne_config);
}

int input_touche_dispo(void)
{
    /* select() permet de savoir si une touche est prete a etre lue. */
    struct timeval tv = {0, 0};
    fd_set ensemble;

    FD_ZERO(&ensemble);
    FD_SET(STDIN_FILENO, &ensemble);

    return select(STDIN_FILENO + 1, &ensemble, NULL, NULL, &tv) > 0;
}

int input_lire_touche(void)
{
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        return c;
    }
    return -1;
}

void input_attendre_ms(int ms)
{
    usleep(ms * 1000);
}

#endif

/* ===================== Partie commune ===================== */

void input_effacer_ecran(void)
{
    /* Code ANSI : efface tout l'ecran + curseur en haut a gauche. */
    printf("\033[2J\033[H");
    fflush(stdout);
}

void input_curseur_accueil(void)
{
    /* Code ANSI : curseur en haut a gauche (sans effacer). */
    printf("\033[H");
    fflush(stdout);
}
