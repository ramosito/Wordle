#ifndef LOGIC_H
#define LOGIC_H

#include "../dictionary/dictionary.h"

//Définition des états possibles pour une lettre
typedef enum {
    MISSING = 0, // Lettre absente (Gris)
    PRESENT = 1, // Lettre présente mais mal placée (Jaune)
    PLACED  = 2  // Lettre bien placée (Vert)
} LetterStatus;

//Structure qui contient le résultat d'une tentative
//On suppose des mots de 5 lettres (si la taille varie, il faudrait utiliser un pointeur et une taille.)
struct AttemptResult {
    LetterStatus status[5]; // Un tableau de 5 états (ex: {PLACED, MISSING, ...})
};

//Prototypes
// Retourne un mot au hasard (pointeur vers une chaîne du dictionnaire existant)
char* pick_random_word(struct Dictionary *d);

//Compare le mot proposé (guess) avec le mot secret (secret)
//Renvoie une structure contenant le tableau des états
struct AttemptResult check_guess(const char *guess, const char *secret);

#endif