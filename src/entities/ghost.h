#ifndef __GHOST_H__
#define __GHOST_H__

#include "entity.h"
#include <stdint.h>


// ************************ Functions ************************

void moveGhost(void);

void ghostInit(uint8_t startX, uint8_t startY);

void ghostReplace(uint8_t startX, uint8_t startY);




#endif /* __GHOST_H__ */
