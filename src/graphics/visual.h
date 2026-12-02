#ifndef __VISUAL_H__
#define __VISUAL_H__

#include "sprites.h"
#include <ti/grlib/grlib.h>


// ************************ Definitions ************************

// Defines the available themes
typedef enum {
    LIGHT,      // 0=light
    DARK,       // 1=dark
    NUM_THEMES
} Theme_t;


// Define a primary and secondary color
typedef struct {
    int32_t primary;
    int32_t secondary;
} CellColors_t;


extern Graphics_Context g_sContext;     // Graphic context
extern const CellColors_t cellColors[NUM_THEMES][NUM_TYPES];    // { PRIMARY, SECONDARY } is associates with a specific theme and cell type



// ************************ Functions ************************

/*
 * Draws pac-man with the right orientation in the specified cell.
 *
 * Params:
 *      - x: row of the maze matrix
 *      - y: col of the maze matrix
 *      - theme: colour palette to be used
 *      - dir: select the correct orientation of pac-man's mouth
 */
void drawPacMan(uint8_t x, uint8_t y, Theme_t theme, Direction_t dir);


/*
 * Draws a specified figure in the specified cell.
 *
 * Params:
 *      - x: row of the maze matrix
 *      - y: col of the maze matrix
 *      - theme: colour palette to be used
 *      - type: selects the appropriate bitmap
 */
void drawCell(uint8_t x, uint8_t y, Theme_t theme, CellType_t type);




#endif /* __VISUAL_H__ */
