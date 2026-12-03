#include "ghost.h"
#include <src/graphics/maze.h>
#include <stdlib.h>


// ************************ Definitions ************************

extern Theme_t theme;

Entity_t ghost;
static CellType_t prev_cell;



// ************************ Functions ************************

void choseRandom(void){
    Direction_t newDirection;

    // Repeating the selection until a new direction is found
    do{
        switch(rand() % 4){
            case 0:
                newDirection = UP;
                break;

            case 1:
                newDirection = DOWN;
                break;

            case 2:
                newDirection = LEFT;
                break;

            case 3:
                newDirection = RIGHT;
                break;
        }
    } while(newDirection == ghost.direction);

    ghost.direction = newDirection;
}




void moveGhost(void){

    // Ghost position before moving
    uint8_t curr_x = ghost.x;
    uint8_t curr_y = ghost.y;

    bool applyMove = false; // Becomes true if a move was found

    CellType_t old_cell = prev_cell; // Since prev_cell gets overwrite when the ghost moves


    switch (ghost.direction) {
           case UP:
               if (curr_x - 1 >= 0 &&
                  (maze[curr_x - 1][curr_y] != WALL && maze[curr_x - 1][curr_y] != GHST)) {

                   // Restores the previous cell as to not override coins or power-ups (other ghosts idk)
                   maze[curr_x][curr_y] = prev_cell;
                   prev_cell = maze[curr_x - 1][curr_y];

                   // Update the new cell with the ghost
                   maze[curr_x - 1][curr_y] = GHST;
                   ghost.x--;

                   applyMove = true;
               }
               else choseRandom(); // If the ghost is stuck, chose a new direction

               break;

           // -----

           case DOWN:
               if (curr_x + 1 < 16 &&
                  (maze[curr_x + 1][curr_y] != WALL && maze[curr_x + 1][curr_y] != GHST)) {

                   maze[curr_x][curr_y] = prev_cell;
                   prev_cell = maze[curr_x + 1][curr_y];

                   maze[curr_x + 1][curr_y] = GHST;
                   ghost.x++;

                   applyMove = true;
               }
               else choseRandom();

               break;

           // -----

           case RIGHT:
               if (curr_y + 1 < 16 &&
                  (maze[curr_x][curr_y + 1] != WALL && maze[curr_x][curr_y + 1] != GHST)) {

                   maze[curr_x][curr_y] = prev_cell;
                   prev_cell = maze[curr_x][curr_y + 1];

                   maze[curr_x][curr_y + 1] = GHST;
                   ghost.y++;

                   applyMove = true;
               } else if(curr_x == LOOP_HOLE_X && curr_y == LOOP_HOLE_RIGHT_Y && maze[curr_x][LOOP_HOLE_LEFT_Y] != GHST) { // Manages right loop hole

                   maze[curr_x][curr_y] = prev_cell;
                   prev_cell = maze[curr_x][LOOP_HOLE_LEFT_Y];

                   maze[curr_x][LOOP_HOLE_LEFT_Y] = GHST;
                   ghost.y = LOOP_HOLE_LEFT_Y;

                   applyMove = true;
               }
               else choseRandom();

               break;

           // -----

           case LEFT:
               if (curr_y - 1 >= 0 &&
                  (maze[curr_x][curr_y - 1] != WALL && maze[curr_x][curr_y - 1] != GHST)) {

                   maze[curr_x][curr_y] = prev_cell;
                   prev_cell = maze[curr_x][curr_y - 1];

                   maze[curr_x][curr_y - 1] = GHST;
                   ghost.y--;

                   applyMove = true;
               } else if (curr_x == LOOP_HOLE_X && curr_y == LOOP_HOLE_LEFT_Y && maze[curr_x][LOOP_HOLE_RIGHT_Y] != GHST) { // Manages left loop hole

                   maze[curr_x][curr_y] = prev_cell;
                   prev_cell = maze[curr_x][LOOP_HOLE_RIGHT_Y];

                   maze[curr_x][LOOP_HOLE_RIGHT_Y] = GHST;
                   ghost.y = LOOP_HOLE_RIGHT_Y;

                   applyMove = true;
               }
               else choseRandom();

               break;

           // -----

           case NONE:
               choseRandom();

               break;
       }



    // If a move was found, the ghost is redrawn in the new position
    if (applyMove) {

        // Ghost in the new position
        drawCell(ghost.x, ghost.y, theme, GHST);

        // Restore previous position using the saved value
        drawCell(curr_x, curr_y, theme, old_cell);
    }
}




void ghostInit(uint8_t startX, uint8_t startY){
    ghost.x = startX;
    ghost.y = startY;
    ghost.direction = NONE;

    prev_cell = SPCE;
}

void ghostReplace(uint8_t startX, uint8_t startY){
    //replace the ghost in the start position
    ghost.x = startX;
    ghost.y = startY;
    ghost.direction = NONE;

    // redraw ghost in the new position
    drawCell(ghost.x, ghost.y, theme, GHST);
    prev_cell = SPCE;
}
