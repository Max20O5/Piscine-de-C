#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAP_SIZE 10


typedef struct Position {
    int x;
    int y;
} Position;

typedef enum BoatOrientation {
    BOAT_HORIZONTAL = 1,
    BOAT_VERTICAL = 0
} BoatOrientation;

typedef struct Boat {
    Position position;
    int length;
    BoatOrientation orientation;
    int hit;
    int sunk;
} Boat;

