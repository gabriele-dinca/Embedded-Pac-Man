#ifndef __GAME_TIMER_H__
#define __GAME_TIMER_H__

#include <stdint.h>




// Initializes the timer
void gameTimerInit(void);

// Clears and starts the timer
void gameTimerStart(void);

// Gets the number of elapsed ticks
uint16_t getElapsedTime(void);




#endif /* __GAME_TIMER_H__ */
