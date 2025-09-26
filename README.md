# Bataille Navale (Battleship Game)

Un jeu de bataille navale classique développé en C, permettant de jouer contre l'ordinateur avec placement manuel ou automatique des navires.

## Description

Ce projet implémente le jeu classique de la bataille navale où le joueur doit couler tous les navires ennemis en devinant leurs positions sur une grille 10x10. Le jeu propose deux modes de placement des navires : manuel pour un contrôle total, ou automatique pour commencer rapidement.

## Fonctionnalités

- 🎯 **Grille de jeu 10x10** (A-J, 1-10)
- 🚢 **5 types de navires** : Porte-avions (5), Croiseur (4), Contre-torpilleur (3), Sous-marin (3), Torpilleur (2)
- 🎮 **Deux modes de placement** :
  - Manuel : placez vos navires où vous voulez
  - Automatique : placement aléatoire instantané
- 💥 **Système de tir** avec feedback visuel (X = touché, O = raté)
- 🎊 **Détection automatique** des navires coulés
- 📊 **Statistiques en temps réel** de l'état de la flotte ennemie
- 🧠 **Gestion mémoire** propre avec libération automatique

## Structure du projet

```
Piscine C/
├── main.c          # Code principal du jeu
├── board/
│   ├── board.c     # Fonctions de gestion du plateau
│   └── board.h     # Définitions et structures
├── config/         # Configuration (vide)
├── display/        # Affichage (vide)
├── game/           # Logique de jeu (vide)
└── README.md       # Ce fichier
```

## Compilation et exécution

### Prérequis
- Compilateur C (gcc, clang, etc.)
- Système supportant les bibliothèques standard C

### Compilation
```bash
gcc -o bataille_navale main.c
```

### Exécution
```bash
./bataille_navale
```

## Comment jouer

1. **Démarrage** : Choisissez le mode de placement de vos navires
   - `1` : Placement manuel (vous choisissez les positions)
   - `2` : Placement automatique (aléatoire)

2. **Placement manuel** : 
   - Format : `LettreNombreDirection`
   - Exemple : `B3H` (horizontal) ou `B3V` (vertical)
   - Le jeu vérifie automatiquement les collisions et les limites

3. **Phase de tir** :
   - Entrez les coordonnées à attaquer (ex: `B5`)
   - `X` = Touché, `O` = Raté
   - Le jeu affiche l'état des navires ennemis après chaque tir

4. **Victoire** : Coulez tous les navires ennemis pour gagner !

## Structures de données

### Position
```c
typedef struct Position {
    int x;  // Coordonnée X (colonne)
    int y;  // Coordonnée Y (ligne)
} Position;
```

### Bateau
```c
typedef struct Boat {
    Position position;          // Position de départ
    int length;                 // Taille du bateau
    BoatOrientation orientation; // HORIZONTAL ou VERTICAL
    int hit;                    // Nombre de cases touchées
    int sunk;                   // 0 = flotte, 1 = coulé
    char *name;                 // Nom du navire
} Boat;
```

### État du jeu
```c
typedef struct GameState {
    char **display_map;  // Grille visible par le joueur
    char **hidden_map;   // Grille complète avec positions des navires
    Boat *boats;         // Tableau des navires
    int boat_count;      // Nombre total de navires
} GameState;
```

## Algorithmes principaux

- **Génération de grille** : Création dynamique avec gestion mémoire
- **Placement intelligent** : Vérification des collisions et espacement
- **Détection de collision** : Algorithme efficace pour vérifier les tirs
- **Placement aléatoire** : Génération avec limite d'essais pour éviter les boucles infinies

## Améliorations possibles

- [ ] Mode multijoueur (joueur vs joueur)
- [ ] Sauvegarde/chargement de partie
- [ ] Interface graphique
- [ ] IA plus intelligente pour l'ennemi
- [ ] Différents niveaux de difficulté
- [ ] Support de grilles personnalisables

## Auteur

Développé dans le cadre de la Piscine C - ESGI

## Licence

Ce projet est développé à des fins éducatives.