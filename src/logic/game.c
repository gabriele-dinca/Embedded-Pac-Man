#include "game.h"
#include <src/entities/pac_man.h>
#include <src/entities/ghost.h>
#include <src/graphics/maze.h>
#include <src/logic/game_timer.h>


// ************************ Definitions ************************

extern Theme_t theme;
extern Entity_t pac_man;
extern Entity_t ghost;

// Saves elapsedTime locally for comparison to check when a tick happens
static uint16_t prevTime;



// ************************ Functions ************************

void initGame(void) {
    drawMaze(theme, 0);

    pacManInit(13, 8);
    ghostInit(1, 1);
    gameTimerInit();

    prevTime = 0;
    gameTimerStart();
}




void playGame(void) {
    initGame(); // Cleans all entities and the maze for a new game

    while(1) {
        PCM_gotoLPM0(); // Put the program to sleep until the next tick

        uint16_t currTime = getElapsedTime();

        if (currTime != prevTime) {
            prevTime = currTime;

            // Pac-Man only moves if it has a direction
            if(pac_man.direction != NONE) movePacMan();

            // Ghosts move regardless of Pac-Man movements
            moveGhost();
        }

        // If Pac-Man and a ghost are on the same cell, then the game ends
        if(pac_man.x == ghost.x && pac_man.y == ghost.y) return;
    }
}
