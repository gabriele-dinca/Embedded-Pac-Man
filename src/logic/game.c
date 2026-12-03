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

    //draw the heart
    drawCell(15, 0, theme, HERT);
    drawCell(15, 1, theme, HERT);
    drawCell(15, 2, theme, HERT);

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

        // If Pac-Man and a ghost are on the same cell, then pacman lose a life
        // If pacman has no more lives, then the game ends
        if(pac_man.x == ghost.x && pac_man.y == ghost.y) {
            drawCell(15, pacManLives()-1, theme, WALL);
            pacManLoseLife();

            if(isPacManDead()) {
                return; // Game ends and the state machine will change to STATE_END
            } else {
                drawCell(pac_man.x, pac_man.y, theme, SPCE);
                pacManReplace(13, 8);
                ghostReplace(1, 1);
            }
        };
    }
}
