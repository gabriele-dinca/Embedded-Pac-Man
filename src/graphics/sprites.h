#ifndef __SPRITES_H__
#define __SPRITES_H__

#include <src/entities/entity.h>
#include <stdint.h>




#define SPRITE_SIZE 8


// Defines the available types of cell which can be found on the matrix
typedef enum {
    COIN,  // 0=coin
    SPCE,  // 1=space
    WALL,  // 2=wall
    PACM,  // 3=pac_man
    POWP,  // 4=power pellet
    GHST,  // 5=ghost
    HERT,  // 6=heart
    NUM_TYPES
} CellType_t ;


// Direction based variation of PacMan
extern const uint8_t pacManBitmap
    [NUM_DIRECTIONS][SPRITE_SIZE][SPRITE_SIZE];

// All available sprites
extern const uint8_t bitmaps
    [NUM_TYPES][SPRITE_SIZE][SPRITE_SIZE];




#endif /* __SPRITES_H__ */
