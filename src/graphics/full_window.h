#ifndef __LOGO_H__
#define __LOGO_H__

#include <stdint.h>
#include <ti/grlib/grlib.h>
#include "../../drivers/LcdDriver/Crystalfontz128x128_ST7735.h"


// ************************ Definitions ************************

// (x,y) coordinates and the radius of the circle
#define PAC_MAN_x 64
#define PAC_MAN_y 50
#define PAC_MAN_radius 40


extern Graphics_Context g_sContext;



// ************************ Functions ************************

// Draws the initial screen of the application
void drawStartLogo(void);

// Draws the press to play screen
void drawContinue(void);

// Draws the final screen with the player score
void drawGameOver(uint16_t score);




#endif /* __LOGO_H__ */
