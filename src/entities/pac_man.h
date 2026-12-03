#ifndef __PAC_MAN_H__
#define __PAC_MAN_H__

#include "entity.h"
#include <stdint.h>
#include <stdbool.h>


// ************************ Functions ************************

void movePacMan(void);

void pacManInit(uint8_t startX, uint8_t startY);

void pacManReplace(uint8_t startX, uint8_t startY);

bool isPacManDead(void);

void pacManLoseLife(void);

int pacManLives(void);




#endif /* __PAC_MAN_H__ */
