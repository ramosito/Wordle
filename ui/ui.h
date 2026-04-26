#ifndef UI_H
#define UI_H

#include <ncurses.h> // Nécessaire pour la bibliothèque graphique
#include "../logic/logic.h"   // Nécessaire pour récupérer la structure AttemptResult



#define PAIR_DEFAULT 1  // Texte standard
#define PAIR_GREEN   2  // Lettre bien placée (Vert)
#define PAIR_YELLOW  3  // Lettre présente mais mal placée (Jaune)
#define PAIR_MISSING 4  // Lettre absente (Gris/Noir)


// Initialise Ncurses, active les couleurs et cache le curseur si besoin
void ui_init();

// Ferme proprement Ncurses et restaure le terminal normal
void ui_cleanup();


// Affiche un texte centré horizontalement à la ligne y
void ui_print(int y, const char *text);

// Demande à l'utilisateur de saisir un mot à la ligne y
// buffer : tableau où sera stocké le mot saisi
void ui_read_guess(int y, char *buffer);

// Affiche une tentative avec les couleurs (Vert/Jaune/Gris) selon le résultat
void ui_display_attempt(int y, const char *word, struct AttemptResult result);

// Affiche l'écran de fin de partie (Victoire ou Défaite)
void ui_game_over(int won, int attempts, const char *secret_word);

#endif