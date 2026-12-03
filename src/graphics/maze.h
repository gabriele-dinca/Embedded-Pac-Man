#ifndef __MAZE_H__
#define __MAZE_H__

#include "../graphics/visual.h"
#include <stdint.h>
#include <ti/grlib/grlib.h>
#include "../../drivers/LcdDriver/Crystalfontz128x128_ST7735.h"


// ************************ Definitions ************************

#define ROWS 16     // number of rows for the maze matrix
#define COLS 16     // number of columns for the maze matrix
#define CELL 8      // dimension of a single entry of the matrix (expressed in pixels)

#define LOOP_HOLE_X 7              // X coordinate of both left and right loophole
#define LOOP_HOLE_LEFT_Y 0         // Y coordinate of the left loophole
#define LOOP_HOLE_RIGHT_Y 15       // Y coordinate of the right loophole


// Graphic context
extern Graphics_Context g_sContext;

/*
 * This matrix is designed to resemble the original Pac-Man maze.
 * It is a 16x16 grid, with each cell drawn as an 8x8-pixel square,
 * filling the 128x128-pixel LCD.
 */
extern CellType_t maze[ROWS][COLS];



// ************************ Functions ************************

/*
 * Initialize the maze using a specified theme and a specified preset
 *
 * Params:
 *     - theme: colour palette to be used
 *     - mazeNumber: selected maze from mazes list
 */
void drawMaze(Theme_t theme, uint8_t mazeNumber);




#endif /* __MAZE_H__ */
