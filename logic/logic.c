#include <stdlib.h>     // pour rand()
#include <string.h>     // pour strlen 
#include "logic.h" 
#include <stdio.h>


//Tirage au sort
char* pick_random_word(struct Dictionary *d) {
    // On verifie que le dico n'est pas vide.
    if(d->size <= 0){
        return NULL;
    }
    // on prend un index aléatoire entre 0 et d->size - 1.
    int random_index = rand() % d->size;
    // on renvoie le mot qui se trouve à cet index dans d->words.
    return d->words[random_index];
}

//Comparaison 
struct AttemptResult check_guess(const char *guess, const char *secret) {
    struct AttemptResult res;
    // On marque tout comme "Manquant" (Gris) par défaut
    for (int i = 0; i < 5; i++) {
        res.status[i] = MISSING;
    }
    // On a besoin de savoir quelles lettres du mot SECRET ont déjà été "utilisées"
    // pour éviter qu'une seule lettre "E" dans le secret valide trois "E" proposés par le joueur.
    int secret_used[5] = {0, 0, 0, 0, 0}; // 0 = libre, 1 = utilisé
    //GESTION DES VERTS (PLACED)
    // Si la lettre du guess est identique à la lettre du secret au même endroit :
    for (int i = 0; i < 5; i++){
        if(guess[i] == secret[i]){
            secret_used[i] = 1;
            res.status[i] = PLACED;
        }
    }
    //GESTION DES JAUNES (PRESENT)
    for (int i = 0; i < 5; i++) {
        // On ne s'occupe que des lettres qui ne sont PAS déjà vertes
        if (res.status[i] != PLACED) {
        // On cherche si la lettre existe ailleurs dans le secret
            for (int j = 0; j < 5; j++) {  
                // Si c'est la bonne lettre et qu'elle n'est pas encore utilisée
                if (secret[j] == guess[i] && secret_used[j] == 0) {
                    res.status[i] = PRESENT; // Jaune
                    secret_used[j] = 1;      // On verrouille pour ne pas la réutiliser
                    break; // on arrête de chercher dès qu'on a trouvé une correspondance
                }
            }
        }
    }
    return res;
}
