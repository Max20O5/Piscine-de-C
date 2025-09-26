#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//pour toupper
#include <ctype.h>
#include <time.h>

#define MAP_SIZE 10

typedef struct Position {
    int x;
    int y;
} Position;

typedef enum BoatOrientation { //orientation des bateaux
    BOAT_HORIZONTAL = 1,
    BOAT_VERTICAL = 0
} BoatOrientation;

typedef struct Boat {
    Position position;          //Coordonnée de départ du bateau (coin supérieur/gauche)
    int length;                 //Taille du bateau
    BoatOrientation orientation;//orientation bateau
    int hit;                    //Nmb de case touchées
    int sunk;                   //touché ou coulé
    char *name;                 //nom du bateau
} Boat;

typedef struct GameState {
    char **display_map;         //carte visible par le jouer
    char **hidden_map;          //carte complète avec positions des bateaux (cachée)
    Boat *boats;                //tableau qui stock bateau
    int boat_count;             //nmb total des bateaux
} GameState;


char **create_map() {
    char **mapp;
    int line_length = MAP_SIZE * 2 + 4;

    mapp = (char **)malloc((MAP_SIZE + 1) * sizeof(char *)); //allocation de 11 pointeurs

    for (int i = 0; i <= MAP_SIZE; i++) {
        mapp[i] = (char *)malloc(line_length * sizeof(char));
        memset(mapp[i], 0, line_length); //crée une chaine vide pour chaque ligne
    }

    sprintf(mapp[0], "   ");
    for (int j = 0; j < MAP_SIZE; j++) {
        char letter[3];
        sprintf(letter, "%c ", 'A' + j);
        strcat(mapp[0], letter); //letter contient A donc ajoute A a map[0]
    }

    for (int i = 1; i <= MAP_SIZE; i++) {
        if (i == 10) {
            sprintf(mapp[i], "10 "); //sprintf car 1 seul chiffre par ligne
        } else {
            sprintf(mapp[i], " %d ", i);
        }

        for (int j = 0; j < MAP_SIZE; j++) {
            strcat(mapp[i], ". ");
        }
    }

    return mapp;
}

//affiche la grille dans la console
void print_map(char **mapp) {
    printf("\n");
    for (int i = 0; i <= MAP_SIZE; i++) {
        printf("%s\n", mapp[i]);
    }
    printf("\n");
}

//Nettoie la memoire
void free_map(char **mapp) {
    for (int i = 0; i <= MAP_SIZE; i++) {
        free(mapp[i]);
    }
    free(mapp);
}

int can_place_ship(char **map, int x, int y, int length, BoatOrientation orientation) {
    if (orientation == BOAT_HORIZONTAL) {
        if (x + length > MAP_SIZE) return 0; //ne depasse pas le bord de droite
    } else {
        if (y + length > MAP_SIZE) return 0; // ne depasse pas le bas
    }

    for (int i = 0; i < length; i++) {
        int pos_x = x;
        int pos_y = y;

        if (orientation == BOAT_HORIZONTAL) {
            pos_x = x + i;
        } else {
            pos_y = y + i;
        }

        //eviter les lettres et les chiffres et espace
        int map_line = pos_y + 1;
        int map_col = pos_x * 2 + 3;

        //bateau deja decu
        if (map[map_line][map_col] == 'B') {
            return 0;
        }

        //compare 3*3 autour de la case
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                int check_x = pos_x + dx;
                int check_y = pos_y + dy;

                //verification case voisine dans la grille
                if (check_x >= 0 && check_x < MAP_SIZE &&
                    check_y >= 0 && check_y < MAP_SIZE) {
                    int check_line = check_y + 1; //eviter lettres
                    int check_col = check_x * 2 + 3; //eviter chiffres et espace
                    if (map[check_line][check_col] == 'B') {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}

void place_ship(char **map, Boat *boat) {
    //chaque bateau taille différent, taille stocké dans lenght
    for (int i = 0; i < boat->length; i++) {
        //position de départ
        int pos_x = boat->position.x;
        int pos_y = boat->position.y;

        if (boat->orientation == BOAT_HORIZONTAL) {
            pos_x = boat->position.x + i; //avance en colonnes
        } else {
            pos_y = boat->position.y + i; //avance en ligne
        }

        int map_line = pos_y + 1; //eviter les lettres
        int map_col = pos_x * 2 + 3; //eviter les chiffres et espaces
        map[map_line][map_col] = 'B'; //remplace . par B
    }
}

void place_ships_manually(GameState *game) {
    int ship_sizes[] = {5, 4, 3, 3, 2}; //taille des bateaux
    //tableau des noms correspondants
    char *ship_names[] = {"Porte-avions", "Croiseur", "Contre-torpilleur", "Sous-marin", "Torpilleur"};

    printf("\n=== PLACEMENT MANUEL DES NAVIRES ===\n");
    printf("Format: Lettre + Nombre + Direction (H ou V)\n");
    printf("Exemple: B3H pour placer horizontalement en B3\n\n");

    for (int i = 0; i < 5; i++) {
        int placed = 0;

        while (!placed) {
            //montre la grille avec les bateaux placés
            printf("Grille actuelle:\n");
            print_map(game->hidden_map);

            printf("Placez votre %s (%d cases)\n", ship_names[i], ship_sizes[i]);
            printf("Position et direction (ex: B3H): ");

            char input[10];
            //lit la saisie avec fgets
            if (fgets(input, sizeof(input), stdin) == NULL) {
                printf("Erreur de lecture!\n");
                continue;
            }

            //supprime \n et le remplace par \0
            size_t len = strlen(input);
            if (len > 0 && input[len-1] == '\n') {
                input[len-1] = '\0';
            }

            //vérifie que la chaine a 3 caracteres
            if (strlen(input) < 3) {
                printf("Format invalide! Utilisez: LettreNombreDirection (ex: B3H)\n");
                continue;
            }

            //variable qui recupere les infos
            char col_char = toupper(input[0]); //stock la lettre
            int row;
            char dir_char;

            int parsed;
            //saisie courte ex: B3H
            if (strlen(input) == 3) {
                //lis 3H car input[1
                parsed = sscanf(&input[1], "%1d%c", &row, &dir_char);
                //A10H lis 10H
            } else if (strlen(input) == 4 && input[1] == '1' && input[2] == '0') {
                row = 10;
                dir_char = toupper(input[3]);
                parsed = 2; //2 infos
            } else {
                //si jamais on elargi la grille au dela de 10, input[1] va sotcker la valeur ex : 12H
                parsed = sscanf(&input[1], "%d%c", &row, &dir_char);
            }

            //si la ligne ou la direction n'est pas bien lue par sscanf
            if (parsed != 2) {
                printf("Format invalide! Utilisez: LettreNombreDirection (ex: B3H)\n");
                continue;
            }

            //transforme lettre en Maj
            dir_char = toupper(dir_char);

            //verifie que la colonne est entre A et J
            if (col_char < 'A' || col_char > 'J') {
                printf("Colonne invalide! Utilisez A-J\n");
                continue;
            }

            //verifie que la ligne est entre 1 et 10
            if (row < 1 || row > 10) {
                printf("Ligne invalide! Utilisez 1-10\n");
                continue;
            }

            //verification de la direction
            if (dir_char != 'H' && dir_char != 'V') {
                printf("Direction invalide! Utilisez H (horizontal) ou V (vertical)\n");
                continue;
            }

            int x = col_char - 'A'; //transforme lettre en index x
            int y = row - 1; //transforme chiffre en index y
            //convertir Horizontal ou Vertical en enum BoatOrientation
            BoatOrientation orientation = (dir_char == 'H') ? BOAT_HORIZONTAL : BOAT_VERTICAL;

            //verifie que bateau peut etre placé
            if (!can_place_ship(game->hidden_map, x, y, ship_sizes[i], orientation)) {
                printf("Placement invalide! Le navire sort de la grille ou chevauche un autre navire.\n");
                continue;
            }

            // Placer le navire
            game->boats[i].position.x = x; //debut
            game->boats[i].position.y = y; //debut
            game->boats[i].length = ship_sizes[i]; //taille
            game->boats[i].orientation = orientation; //vertical ou horizontal
            game->boats[i].hit = 0; //nmb case touché
            game->boats[i].sunk = 0; // coulé ou non
            game->boats[i].name = ship_names[i]; //nom

            //appelle place ship qui place les B sur les places que occupe bateau
            place_ship(game->hidden_map, &game->boats[i]);
            printf("%s place avec succes!\n\n", ship_names[i]);
            placed = 1; //permet de sortir de la boucle while
        }
    }

    printf("Tous les navires ont ete places!\n");
    print_map(game->hidden_map);
}

int place_ship_randomly(char **map, Boat *boat, int ship_size, char *ship_name) {
    int attempts = 0; //limite le nombre d'essai a 100

    while (attempts < 100) {
        int x = rand() % MAP_SIZE; //colonne aléatoire entre 0 et 9
        int y = rand() % MAP_SIZE; //ligne aléatoire entre 0 et 9
        int direction = rand() % 2; // direction aléatoire
        //convertir direction en horizontal ou vertical
        BoatOrientation orientation = direction ? BOAT_HORIZONTAL : BOAT_VERTICAL;

        //verifie que le bateau peut etre placé
        if (can_place_ship(map, x, y, ship_size, orientation)) {
            boat->position.x = x;
            boat->position.y = y;
            boat->length = ship_size;
            boat->orientation = orientation;
            boat->hit = 0;
            boat->sunk = 0;
            boat->name = ship_name;

            ////appelle place ship qui place les B sur les places que occupe bateau
            place_ship(map, boat);
            return 1;
        }
        //incremente les essai limité a 100
        attempts++;
    }
    return 0;
}

void place_all_ships_randomly(GameState *game) {
    //contient taille bateau
    int ship_sizes[] = {5, 4, 3, 3, 2};
    //contient nom bateau
    char *ship_names[] = {"Porte-avions", "Croiseur", "Contre-torpilleur", "Sous-marin", "Torpilleur"};

    printf("\nPlacement aleatoire des navires...\n");

    for (int i = 0; i < 5; i++) {
        //appelle la focntion juste au dessus pour placé un bateau
        if (place_ship_randomly(game->hidden_map, &game->boats[i], ship_sizes[i], ship_names[i])) {
            printf("%s place avec succes\n", ship_names[i]);
        } else {
            printf("ERREUR: Impossible de placer %s\n", ship_names[i]);
        }
    }

    printf("Placement termine!\n");
}

int placement_menu() {
    int choice; // stock choix utilisateur
    char input[10]; //lire saisie utilisateur avec fgets

    //affiche menu dans console
    printf("\n=== MENU DE PLACEMENT ===\n");
    printf("1. Placement manuel\n");
    printf("2. Placement aleatoire\n");
    printf("\nVotre choix (1 ou 2): ");

    //permet de repeter la saisie jusqu'a qu'elle sois correcte
    while (1) {
        //lit la ligne de l'utilisateur
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Erreur de lecture!\n");
            continue;
        }

        //tente de lire un entier -> retourne 1 et analyse si entier est 1 ou 2
        if (sscanf(input, "%d", &choice) == 1 && (choice == 1 || choice == 2)) {
            return choice;
        }

        printf("Choix invalide! Entrez 1 ou 2: ");
    }
}

Position get_player_input() {
    char input[10]; //stock saisie utilisateur
    char col_char; //lettre colonne
    int row; //numero ligne
    Position pos; //position qui contient indice x et y

    while (1) {
        printf("Entrez les coordonnees (ex: B5): ");

        //lit la ligne saisie (max 9 caracteres + le \0)
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Erreur de lecture!\n");
            continue;
        }

        //on remplace le \n par \0 pour que chaine correctement terminée
        size_t len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        }

        //saisie doit faire 2/3 caracteres
        if (strlen(input) < 2 || strlen(input) > 3) {
            printf("Format invalide! Utilisez le format: Lettre + Nombre (ex: A1, B10)\n");
            continue;
        }

        //convertir min en MAJ et verifie lettre comprise entre A et J
        col_char = toupper(input[0]);

        if (col_char < 'A' || col_char > 'J') {
            printf("Colonne invalide! Utilisez une lettre de A a J.\n");
            continue;
        }

        //verifie que c'est un entier
        if (sscanf(&input[1], "%d", &row) != 1) {
            printf("Ligne invalide! Utilisez un nombre de 1 a 10.\n");
            continue;
        }

        //compris entre 1 et 10
        if (row < 1 || row > 10) {
            printf("Ligne invalide! Utilisez un nombre de 1 a 10.\n");
            continue;
        }

        //conversion en indice de la grille
        pos.x = col_char - 'A';
        pos.y = row - 1;

        return pos;
    }
}

int check_boat_hit(Position pos, Boat boats[], int boat_count, int *boat_index) {
    //index du bateau et coordonnées du debut du bateau
    for (int b = 0; b < boat_count; b++) {
        int start_x = boats[b].position.x;
        int start_y = boats[b].position.y;

        //parcours chaque case du bateau
        for (int i = 0; i < boats[b].length; i++) {
            int boat_x, boat_y;

            //calcul de la position de chaque case
            if (boats[b].orientation == BOAT_HORIZONTAL) {
                boat_x = start_x + i;
                boat_y = start_y;
            } else {
                boat_x = start_x;
                boat_y = start_y + i;
            }

            //compare coordonnées case avec case attaquée
            if (boat_x == pos.x && boat_y == pos.y) {
                *boat_index = b;
                return 1; //si bateau touché
            }
        }
    }
    return 0;
}

void check_boat_sunk(Boat *boat, char **hidden_map) {
    int hits = 0;
    int start_x = boat->position.x;
    int start_y = boat->position.y;

    for (int i = 0; i < boat->length; i++) {
        int pos_x, pos_y;

        if (boat->orientation == BOAT_HORIZONTAL) {
            pos_x = start_x + i;
            pos_y = start_y;
        } else {
            pos_x = start_x;
            pos_y = start_y + i;
        }

        //acceder a la case correspondante dans hidden map
        int map_line = pos_y + 1;
        int map_col = pos_x * 2 + 3;

        //verifie si case touchée
        if (hidden_map[map_line][map_col] == 'X') {
            hits++;
        }
    }

    boat->hit = hits; //mis a jour
    //si toutes les cases touchées = coulées
    if (hits == boat->length && !boat->sunk) {
        boat->sunk = 1;
        printf("\n>>> %s COULE! <<<\n", boat->name);
    }
}

void attack(GameState *game, Position position) {
    int map_line = position.y + 1;
    int map_col = position.x * 2 + 3;

    //verifie si case deja attaqué
    if (game->display_map[map_line][map_col] == 'X' ||
        game->display_map[map_line][map_col] == 'O') {
        printf("Position deja attaquee! Choisissez une autre case.\n");
        return;
    }

    //vérif si bateau touché
    int boat_index;
    if (check_boat_hit(position, game->boats, game->boat_count, &boat_index)) {
        game->display_map[map_line][map_col] = 'X'; //X sur partie visible
        game->hidden_map[map_line][map_col] = 'X'; //X sur l'etat de la partie
        printf("\n*** TOUCHE! ***\n");
        check_boat_sunk(&game->boats[boat_index], game->hidden_map); //verifie si bateau coule
    } else {
        //si bateau pas touché
        game->display_map[map_line][map_col] = 'O';//O sur partie visible
        game->hidden_map[map_line][map_col] = 'O';//O sur l'etat de la partie
        printf("\n*** A l'eau! ***\n");
    }
}

int check_victory(GameState *game) {
    //parcours de tout les bateaux
    for (int i = 0; i < game->boat_count; i++) {
        if (!game->boats[i].sunk) {
            return 0;
        }
    }
    return 1;
}

void print_stats(GameState *game) {
    printf("\n=== Etat de la flotte ennemie ===\n");
    for (int i = 0; i < game->boat_count; i++) {
        printf("%s (%d cases): ", game->boats[i].name, game->boats[i].length);
        //verifie l'etat du bateau
        if (game->boats[i].sunk) {
            printf("COULE\n");
        } else if (game->boats[i].hit > 0) {
            printf("TOUCHE (%d/%d)\n", game->boats[i].hit, game->boats[i].length);
        } else {
            printf("INTACT\n");
        }
    }
    printf("\n");
}

int main() {
    printf("\n==================================\n");
    printf("      BATAILLE NAVALE\n");
    printf("==================================\n");

    //initialise generateur de nombre aleatoire
    srand(time(NULL));

    GameState player_game;
    player_game.display_map = create_map(); //carte visible
    player_game.hidden_map = create_map(); //carte complete
    player_game.boats = malloc(5 * sizeof(Boat)); //tableau des 5 bateaux
    player_game.boat_count = 5; //nmb de bateaux

    //pareil pour l'ennemi
    GameState enemy_game;
    enemy_game.display_map = create_map();
    enemy_game.hidden_map = create_map();
    enemy_game.boats = malloc(5 * sizeof(Boat));
    enemy_game.boat_count = 5;

    //affiche du menu
    printf("\n--- PLACEMENT DE VOS NAVIRES ---\n");
    int player_choice = placement_menu();

    if (player_choice == 1) {
        place_ships_manually(&player_game);
    } else {
        place_all_ships_randomly(&player_game);
        printf("\nVoici vos navires:\n");
        print_map(player_game.hidden_map);
    }

    printf("\n--- PLACEMENT DES NAVIRES ENNEMIS ---\n");
    place_all_ships_randomly(&enemy_game);
    printf("Les navires ennemis ont ete places.\n");

    printf("\nAppuyez sur Entree pour commencer la bataille...");
    getchar();

    //boucle jusqu'a que tout les bateaux ennemies sois coulées
    int turn = 0;
    while (!check_victory(&enemy_game)) {
        turn++;
        printf("\n========== TOUR %d ==========\n", turn);

        printf("Grille d'attaque:\n");
        print_map(enemy_game.display_map); //grille de tir actuelle

        print_stats(&enemy_game); //etat bateau ennemi

        Position target = get_player_input();//saisir coordonées case à attaqué

        attack(&enemy_game, target); //met a jour hidden et display mapp
    }

    printf("\n\n*** FELICITATIONS! ***\n");
    printf("Vous avez coule toute la flotte ennemie en %d tours!\n\n", turn);

    printf("=== Grille finale ===\n");
    print_map(enemy_game.display_map); //affiche grille finale

    //liberation de memoire
    free_map(player_game.display_map);
    free_map(player_game.hidden_map);
    free_map(enemy_game.display_map);
    free_map(enemy_game.hidden_map);
    free(player_game.boats);
    free(enemy_game.boats);

    return 0;
}