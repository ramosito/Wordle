#ifndef DICTIONARY_H
#define DICTIONARY_H


struct Dictionary {
    char **words;   
    int size;
    int capacity;
};


struct Dictionary dictionary_init();
void dictionary_add(struct Dictionary *d, char *word);
void dictionary_free(struct Dictionary *d);
struct Dictionary populate_dictionary(char* filename);

#endif