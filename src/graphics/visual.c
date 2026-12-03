#include "visual.h"


const CellColors_t cellColors[NUM_THEMES][NUM_TYPES] = {
   [LIGHT] = {
       [COIN] = { GRAPHICS_COLOR_WHITE, GRAPHICS_COLOR_GOLD },
       [SPCE] = { GRAPHICS_COLOR_WHITE, GRAPHICS_COLOR_WHITE },
       [WALL] = { GRAPHICS_COLOR_GRAY, GRAPHICS_COLOR_GRAY },
       [PACM] = { GRAPHICS_COLOR_WHITE, GRAPHICS_COLOR_ORANGE },
       [POWP] = { GRAPHICS_COLOR_WHITE, GRAPHICS_COLOR_GOLD },
       [GHST] = { GRAPHICS_COLOR_WHITE, GRAPHICS_COLOR_BLUE },
       [HERT] = { GRAPHICS_COLOR_GRAY, GRAPHICS_COLOR_RED }
   },

    [DARK] = {
        [COIN] = { GRAPHICS_COLOR_BLACK, GRAPHICS_COLOR_GOLD },
        [SPCE] = { GRAPHICS_COLOR_BLACK, GRAPHICS_COLOR_BLACK },
        [WALL] = { GRAPHICS_COLOR_BLUE, GRAPHICS_COLOR_BLUE },
        [PACM] = { GRAPHICS_COLOR_BLACK, GRAPHICS_COLOR_YELLOW },
        [POWP] = { GRAPHICS_COLOR_BLACK, GRAPHICS_COLOR_GOLD },
        [GHST] = { GRAPHICS_COLOR_BLACK, GRAPHICS_COLOR_MAGENTA },
        [HERT] = { GRAPHICS_COLOR_BLUE, GRAPHICS_COLOR_RED }
    }

};




void drawPacMan(uint8_t x, uint8_t y, Theme_t theme, Direction_t dir) {
    int8_t i, j;

    for (i = 0; i < SPRITE_SIZE; i++) {
        for (j = 0; j < SPRITE_SIZE; j++) {
             if (pacManBitmap[dir][i][j] == 0) {
                 Graphics_setForegroundColor(&g_sContext, cellColors[theme][PACM].primary);
             } else {
                 Graphics_setForegroundColor(&g_sContext, cellColors[theme][PACM].secondary);
             }

             Graphics_drawPixel(&g_sContext,
                                y * SPRITE_SIZE + j,
                                x * SPRITE_SIZE + i);
        }
    }
}




void drawCell(uint8_t x, uint8_t y, Theme_t theme, CellType_t type) {
    int8_t i, j;

    for (i = 0; i < SPRITE_SIZE; i++) {
        for (j = 0; j < SPRITE_SIZE; j++) {
             if (bitmaps[type][i][j] == 0) {
                 Graphics_setForegroundColor(&g_sContext, cellColors[theme][type].primary);
             } else {
                 Graphics_setForegroundColor(&g_sContext, cellColors[theme][type].secondary);
             }

             Graphics_drawPixel(&g_sContext,
                                y * SPRITE_SIZE + j,
                                x * SPRITE_SIZE + i);
        }
    }
}
