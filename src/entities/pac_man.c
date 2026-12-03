#include "pac_man.h"
#include <src/graphics/maze.h>
#include <src/graphics/visual.h>


// ************************ Definitions ************************

#define X 0
#define Y 1

/* ADC results buffer */
static uint16_t XY_Movement[2];

extern Theme_t theme;

Entity_t pac_man;
uint16_t score = 0;
uint8_t lives = 3;



// ************************ Functions ************************

void movePacMan(void) {

    // Pac-Man position before moving
    uint8_t curr_x = pac_man.x;
    uint8_t curr_y = pac_man.y;

    bool applyMove = false; // Becomes true if a move was found


    switch (pac_man.direction) {
        case UP:
            if (curr_x - 1 >= 0 && maze[curr_x - 1][curr_y] != WALL) {

                // Increase the score if Pac-Man goes over a coin
                if(maze[curr_x - 1][curr_y] == COIN) score ++;

                maze[curr_x][curr_y] = SPCE;
                maze[curr_x - 1][curr_y] = PACM;
                pac_man.x--;

                applyMove = true;
            }
            break;

        // -----

        case DOWN:
            if (curr_x + 1 < 16 && maze[curr_x + 1][curr_y] != WALL) {

                if(maze[curr_x + 1][curr_y] == COIN) score ++;

                maze[curr_x][curr_y] = SPCE;
                maze[curr_x + 1][curr_y] = PACM;
                pac_man.x++;

                applyMove = true;
            }
            break;

        // -----

        case RIGHT:
            if (curr_y + 1 < 16 && maze[curr_x][curr_y + 1] != WALL) {

                if(maze[curr_x][curr_y + 1] == COIN) score ++;

                maze[curr_x][curr_y] = SPCE;
                maze[curr_x][curr_y + 1] = PACM;
                pac_man.y++;

                applyMove = true;
            } else if(curr_x == LOOP_HOLE_X && curr_y == LOOP_HOLE_RIGHT_Y) { // Manages right loop hole

                if(maze[curr_x][LOOP_HOLE_LEFT_Y] == COIN) score ++;

                maze[curr_x][curr_y] = SPCE;
                maze[curr_x][LOOP_HOLE_LEFT_Y] = PACM;
                pac_man.y = LOOP_HOLE_LEFT_Y;

                applyMove = true;
            }
            break;

        // -----

        case LEFT:
            if (curr_y - 1 >= 0 && maze[curr_x][curr_y - 1] != WALL) {

                if(maze[curr_x][curr_y - 1] == COIN) score ++;

                maze[curr_x][curr_y] = SPCE;
                maze[curr_x][curr_y - 1] = PACM;
                pac_man.y--;

                applyMove = true;
            } else if (curr_x == LOOP_HOLE_X && curr_y == LOOP_HOLE_LEFT_Y) { // Manages left loop hole

                if(maze[curr_x][LOOP_HOLE_RIGHT_Y] == COIN) score ++;

                maze[curr_x][curr_y] = SPCE;
                maze[curr_x][LOOP_HOLE_RIGHT_Y] = PACM;
                pac_man.y = LOOP_HOLE_RIGHT_Y;

                applyMove = true;
            }
            break;

        // -----

        case NONE:
            // should not move
            break;
    }



    /*
     * If it was possible to move pac-man in one of the 4 possible direction,
     * pac-man is drawn on the new position.
     */
    if (applyMove) {

        // new pac-man position
        drawPacMan(pac_man.x, pac_man.y, theme, pac_man.direction);

        // old pac-man position
        drawCell(curr_x, curr_y, theme, SPCE);
    }

}




void _adcInit(){
    /* Configures Pin 6.0 and 4.4 as ADC input */
        GPIO_setAsPeripheralModuleFunctionInputPin(GPIO_PORT_P6,
                                                   GPIO_PIN0,
                                                   GPIO_TERTIARY_MODULE_FUNCTION);

        GPIO_setAsPeripheralModuleFunctionInputPin(GPIO_PORT_P4,
                                                   GPIO_PIN4,
                                                   GPIO_TERTIARY_MODULE_FUNCTION);

        /* Initializing ADC (ADCOSC/64/8) */
        ADC14_enableModule();
        ADC14_initModule(ADC_CLOCKSOURCE_ADCOSC,
                         ADC_PREDIVIDER_64,
                         ADC_DIVIDER_8,
                         0);

        /* Configuring ADC Memory (ADC_MEM0 - ADC_MEM1 (A15, A9)  with repeat)
             * with internal 2.5v reference */
        ADC14_configureMultiSequenceMode(ADC_MEM0, ADC_MEM1, true);

        ADC14_configureConversionMemory(ADC_MEM0,
                                        ADC_VREFPOS_AVCC_VREFNEG_VSS,
                                        ADC_INPUT_A15, ADC_NONDIFFERENTIAL_INPUTS);

        ADC14_configureConversionMemory(ADC_MEM1,
                                        ADC_VREFPOS_AVCC_VREFNEG_VSS,
                                        ADC_INPUT_A9, ADC_NONDIFFERENTIAL_INPUTS);

        /* Enabling the interrupt when a conversion on channel 1 (end of sequence)
         *  is complete and enabling conversions */
        ADC14_enableInterrupt(ADC_INT1);

        /* Enabling Interrupts */
        Interrupt_enableInterrupt(INT_ADC14);
        Interrupt_enableMaster();

        /* Setting up the sample timer to automatically step through the sequence
         * convert.
         */
        ADC14_enableSampleTimer(ADC_AUTOMATIC_ITERATION);

        /* Triggering the start of the sample */
        ADC14_enableConversion();
        ADC14_toggleConversionTrigger();
}




/* This interrupt is fired whenever a conversion is completed and placed in
 * ADC_MEM1. This signals the end of conversion and the results array is
 * grabbed and placed in XY_Movement */
void ADC14_IRQHandler(void) {
    uint64_t status;

    status = ADC14_getEnabledInterruptStatus();
    ADC14_clearInterruptFlag(status);

    /* ADC_MEM1 conversion completed */
    if(status & ADC_INT1) {

        /* Store ADC14 conversion results */
        XY_Movement[X] = ADC14_getResult(ADC_MEM0);
        XY_Movement[Y] = ADC14_getResult(ADC_MEM1);

        if ((XY_Movement[X] >= 4000 && XY_Movement[X] < 10000) &&
            (XY_Movement[Y] >= 4000 && XY_Movement[Y] < 10000)) {
            // No action is needed
            return;
        }


        if (XY_Movement[Y] >= 10000) { // UP
            pac_man.direction = UP;

        } else if (XY_Movement[Y] < 4000) { // DOWN
            pac_man.direction = DOWN;

        } else if (XY_Movement[X] >= 10000) { // RIGHT
            pac_man.direction = RIGHT;

        } else if (XY_Movement[X] < 4000) { // LEFT
            pac_man.direction = LEFT;

        }
    }
}




void pacManInit(uint8_t startX, uint8_t startY){
    pac_man.x = startX;
    pac_man.y = startY;
    pac_man.direction = NONE;

    score = 0;
    lives = 3;

    _adcInit();
}

void pacManReplace(uint8_t startX, uint8_t startY){
    pac_man.x = startX;
    pac_man.y = startY;
    pac_man.direction = NONE;

    // redraw pac-man in the new position
    drawPacMan(pac_man.x, pac_man.y, theme, pac_man.direction);
}

bool isPacManDead(void){
    return (lives == 0);
}

void pacManLoseLife(void){
    if(lives > 0) lives--;
}

int pacManLives(void) {
    return lives;
}
