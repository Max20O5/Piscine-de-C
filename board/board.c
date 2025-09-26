#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAP_SIZE 10
#include "board.h"


char **create_map() {
    char **mapp;
    int line_length = MAP_SIZE * 2 + 4;

    mapp = (char **)malloc((MAP_SIZE + 1) * sizeof(char *));

    for (int i = 0; i <= MAP_SIZE; i++) {
        mapp[i] = (char *)malloc(line_length * sizeof(char));
        memset(mapp[i], 0, line_length);
    }

    // Première ligne : en-tête avec les lettres
    sprintf(mapp[0], "   ");
    for (int j = 0; j < MAP_SIZE; j++) {
        char letter[3];
        sprintf(letter, "%c ", 'A' + j);
        strcat(mapp[0], letter);
    }

    // Lignes suivantes : numéros + grille
    for (int i = 1; i <= MAP_SIZE; i++) {
        if (i == 10) {
            sprintf(mapp[i], "10 ");
        } else {
            sprintf(mapp[i], " %d ", i);
        }

        for (int j = 0; j < MAP_SIZE; j++) {
            strcat(mapp[i], ". ");
        }
    }

    return mapp;
}

void place_boats_on_map(char **mapp, Boat boats[], int boat_count) {
    int nb_types = sizeof(boat_types) / sizeof(boat_types[0]);

    for (int b = 0; b < nb_types; b++) {
        int start_x = boats[b].position.x;
        int start_y = boats[b].position.y;

        // Vérifier si la position est dans les limites
        if (start_x >= 0 && start_x < MAP_SIZE && start_y >= 0 && start_y < MAP_SIZE) {

            for (int i = 0; i < boats[b].length; i++) {
                int pos_x, pos_y;

                if (boats[b].orientation == BOAT_HORIZONTAL) {
                    pos_x = start_x + i;
                    pos_y = start_y;
                } else { // BOAT_VERTICAL
                    pos_x = start_x;
                    pos_y = start_y + i;
                }

                // Vérifier que chaque case du bateau est dans les limites
                if (pos_x >= 0 && pos_x < MAP_SIZE && pos_y >= 0 && pos_y < MAP_SIZE) {
                    // Placer le bateau sur la carte (ligne = pos_y + 1, colonne = pos_x * 2 + 3)
                    int map_line = pos_y + 1;
                    int map_col = pos_x * 2 + 3;
                    mapp[map_line][map_col] = 'B';
                }
            }
        }
    }
}

void print_map(char **mapp) {
    for (int i = 0; i <= MAP_SIZE; i++) {
        printf("%s\n", mapp[i]);
    }
}

void free_map(char **mapp) {
    for (int i = 0; i <= MAP_SIZE; i++) {
        free(mapp[i]);
    }
    free(mapp);
}