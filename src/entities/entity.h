#ifndef __ENTITY_H__
#define __ENTITY_H__

#include <stdint.h>


// ************************ Definitions ************************

// Available directions
typedef enum {
    UP,
    DOWN,
    RIGHT,
    LEFT,
    NONE,
    NUM_DIRECTIONS
} Direction_t;


// Current position of the Entity on the maze
typedef struct {
    uint8_t x;
    uint8_t y;
    Direction_t direction;
} Entity_t;




#endif /* __ENTITY_H__ */
