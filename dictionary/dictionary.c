#include <stdlib.h>
#include <string.h>
#include "dictionary.h"
#include <stdio.h>

struct Dictionary dictionary_init() {
    struct Dictionary d;
    d.words = malloc(2 * sizeof(char*));
    if (d.words == NULL){
        perror("Erreur malloc init");
        exit(1);
    }
    d.size = 0;
    d.capacity = 2;
    return d;
}

void dictionary_add(struct Dictionary *d ,char *newword){
    if(d->size >= d->capacity){
        d->capacity = d->capacity * 2;
        // On agrandit le tableau
        char **newwords = realloc(d->words, d->capacity * sizeof(char*));
        if (newwords == NULL) { //par sécurité
            perror("Erreur realloc");
            exit(1);
        }
        d->words = newwords;
    }
    d->words[d->size] = strdup(newword);  
    d->size += 1;
}

void dictionary_free(struct Dictionary *d){
    for (int i = 0; i < d->size; i++) {
        free(d->words[i]);
    }
    free(d->words); // On libère le tableau
    d->words = NULL;
    d->size = 0;
    d->capacity = 0; 
}

struct Dictionary populate_dictionary(char* filename){
    FILE* f = fopen(filename, "r");
    if (!f) {
        perror("Error opening file");
        exit(1);
    }

    struct Dictionary d = dictionary_init();

    char buffer[128];
    while (fgets(buffer, 127, f)) {
        buffer[strcspn(buffer, "\n")] = 0;

        // On n'ajoute que si la ligne n'est pas vide
        if (strlen(buffer) > 0) {
            dictionary_add(&d, buffer);
        }
    }
    
    fclose(f);
    return d;
}