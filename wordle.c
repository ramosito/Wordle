#include <stdio.h>
#include <stdlib.h>
#include <time.h>      // srand()
#include <string.h>


#include "dictionary/dictionary.h" 
#include "logic/logic.h"
#include "ui/ui.h"

#define MAX_ATTEMPTS 6 

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <fichier_dictionnaire.txt>\n", argv[0]);
        return 1;
    }
    // initialisation de l'aléatoire 
    srand(time(NULL));
    //Initialisation de l'interface graphique (Ncurses)
    ui_init();
    //on affiche un petit message de chargement car ça peut être rapide
    ui_print(5, "Chargement du dictionnaire...");
    struct Dictionary dict = populate_dictionary(argv[1]);

    if (dict.size == 0) {
        ui_cleanup();
        printf("Erreur : Impossible de lire le dictionnaire\n");
        return 1;
    }

    //Choix du mot secret
    char *secret = pick_random_word(&dict);

    //boucle de jeu
    char guess[6]; // 5 lettres + \0 de fin de chaîne
    int attempts = 0;
    int won = 0;   // 0 = faux 1 = vrai

    clear(); 

    //Tant qu'on n'a pas gagné ET qu'il reste des essais
    while (!won && attempts < MAX_ATTEMPTS) {
        ui_read_guess(attempts, guess);
        struct AttemptResult res = check_guess(guess, secret);
        // on affiche le résultat coloré
        ui_display_attempt(attempts, guess, res);
        // On compte combien de lettre sont "PLACED" (Vertes)
        int correct_letters = 0;
        for (int i = 0; i < 5; i++) {
            if (res.status[i] == PLACED) {
                correct_letters++;
            }
        }
        if (correct_letters == 5) {
            won = 1;
        }
        attempts++; // On passe à l'essai suivant
    }

    // fin de partie
    ui_game_over(won, attempts, secret);

    ui_cleanup();         
    dictionary_free(&dict);
    return 0;
}



