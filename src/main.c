#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "game.h"

Game game;

int main() {
    srand((unsigned int)time(NULL));
    game.running = true;
    if (sdl_init(&game)) {
        loop(&game);
    } else {
        printf("Hru se nepodarilo spustit \n");
        return 1;
        }
    return 0;
}
