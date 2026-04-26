#define OFFSET_Y 5  // Le jeu commence 5 lignes plus bas


#include <ncurses.h>
#include <string.h>
#include "ui.h" 

void ui_init() {
    initscr();            
    cbreak();             
    noecho();             
    keypad(stdscr, TRUE); 
    curs_set(1);          

    if (has_colors()) {
        start_color();
        use_default_colors(); 
        
        // pour la lisibilité on écrit en noir lorsque le fond est coloré
        init_pair(PAIR_DEFAULT, COLOR_WHITE, -1);    //-1 est transparant      
        init_pair(PAIR_GREEN,   COLOR_BLACK, COLOR_GREEN); 
        init_pair(PAIR_YELLOW,  COLOR_BLACK, COLOR_YELLOW);
        init_pair(PAIR_MISSING, COLOR_WHITE, COLOR_BLACK); 
    }
}

void ui_cleanup() {
    endwin(); 
}

void ui_print(int y, const char *text) {
    int width = getmaxx(stdscr);
    int len = strlen(text);
    int x = (width / 2) - (len / 2);
    mvprintw(y, x, "%s", text);
}

void ui_read_guess(int row, char *buffer) {
    int width = getmaxx(stdscr);

    // On nettoie le haut
    move(0, 0); clrtoeol();
    move(1, 0); clrtoeol();
    
    attron(A_BOLD); //
    ui_print(0, "=== WORDLE ISEN ===");
    attroff(A_BOLD);
    
    ui_print(1, "Tapez un mot de 5 lettres et faites Entree");


    // La ligne réelle où on tape = row (numéro d'essai) + le décalage
    int display_row = row + OFFSET_Y;
    
    // On nettoie la ligne de saisie
    move(display_row, 0);
    clrtoeol();

    // On calcule la position X pour centrer le curseur
    int x = (width / 2) - (5 / 2);
    
    echo();      // Réactive l'affichage des touches
    curs_set(1); // Montre le curseur
    
    // On demande la saisie à la position décalée
    mvgetnstr(display_row, x, buffer, 5);
    
    noecho();    // Cache l'affichage
    curs_set(0); // Cache le curseur
}

void ui_display_attempt(int row, const char *guess, struct AttemptResult res) {
    int width = getmaxx(stdscr);
    int x_start = (width / 2) - (5 / 2);
    
    // On applique le même décalage
    int display_row = row + OFFSET_Y;

    // On efface la ligne (au cas où il reste des traces de la saisie)
    move(display_row, 0);
    clrtoeol();

    for (int i = 0; i < 5; i++) {
        int current_pair = PAIR_DEFAULT;
        switch (res.status[i]) {
            case PLACED:  current_pair = PAIR_GREEN; break;
            case PRESENT: current_pair = PAIR_YELLOW; break;
            default:      current_pair = PAIR_MISSING; break;
        }

        attron(COLOR_PAIR(current_pair));
        mvprintw(display_row, x_start + i, "%c", guess[i]); 
        attroff(COLOR_PAIR(current_pair));
    }
    refresh();
}



void ui_game_over(int won, int attempts, const char *secret_word) {
    // On efface l'écran pour être sûr d'avoir la place
    clear();
    
    int width = getmaxx(stdscr);
    int row = 10; // On affiche au milieu de l'écran vide

    if (won) {
        attron(COLOR_PAIR(PAIR_GREEN) | A_BOLD); // Vert + Gras
        char msg[100];
        snprintf(msg, 100, "BRAVO ! TROUVE EN %d ESSAIS !", attempts);
        
        // Centrage
        int x = (width / 2) - (strlen(msg) / 2);
        mvprintw(row, x, "%s", msg);
        attroff(COLOR_PAIR(PAIR_GREEN) | A_BOLD);
    } else {
        attron(COLOR_PAIR(PAIR_MISSING) | A_BOLD);
        char msg[100];
        // si secret_word est NULL ou invalide ça plante 
        snprintf(msg, 100, "PERDU... LE MOT ETAIT : %s", secret_word);
        
        int x = (width / 2) - (strlen(msg) / 2);
        mvprintw(row, x, "%s", msg);
        attroff(COLOR_PAIR(PAIR_MISSING) | A_BOLD);
    }

    // Message pour quitter
    char *quit = "[ Appuyez sur une touche pour quitter ]";
    mvprintw(row + 3, (width / 2) - (strlen(quit) / 2), "%s", quit);

    refresh();  // Affiche les changements
    flushinp(); // Vide le clavier (oublie les "Entrée" du jeu)
    getch();    // Attend une nouvelle pression
}