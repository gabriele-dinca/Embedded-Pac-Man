#include "state_machine.h"
#include "../../drivers/HAL_OPT3001.h"
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>
#include <stdio.h>
#include "../graphics/full_window.h"
#include "../logic/game.h"
#include "../graphics/visual.h"


// ************************ Definitions ************************

// Light sensor config
#define themeThreshold 200.0f

extern uint16_t score;

State_t current_state = STATE_INIT;
StateMachine_t fsm[] = {
   {STATE_INIT, fn_INIT},
   {STATE_PLAY, fn_PLAY},
   {STATE_END, fn_END}
};
Theme_t theme;



// ************************ Functions ************************

void fn_INIT() {
    // Draw Pac-Man picture on startup
    drawStartLogo();


    // Obtain lux value from light sensor
    float lux = OPT3001_getLux();
    printf("lux: %f\n", lux);

    // Select theme mode based on the sensed value
    if (lux < themeThreshold) {
        theme = DARK;
    } else {
        theme = LIGHT;
    }


    // Play melody
    // playMelody();

    // Draw information to continue
    drawContinue();
}




void fn_PLAY() {
    playGame(); // Returns only when Pac-Man is caught by a ghost

    current_state = STATE_END;
}




void fn_END(){
    // Draw Game-Over window with score
    drawGameOver(score);
}




void state_machine(void) {

    // Set P5.1 as input pin
    GPIO_setAsInputPinWithPullUpResistor(GPIO_PORT_P5, GPIO_PIN1);
    GPIO_enableInterrupt(GPIO_PORT_P5, GPIO_PIN1);

    // Interrupt_enableSleepOnIsrExit();
    Interrupt_enableInterrupt(INT_PORT5);

    /* Enabling MASTER interrupts */
    Interrupt_enableMaster();


    // Initialize the game
    fn_INIT();

    State_t previous_state = STATE_INIT;

    /* Sleeping when not in use */
    while (1)
    {
        PCM_gotoLPM0();

        // Calls state function only if there's a change in the current state
        if(current_state < NUM_STATES && current_state != previous_state){
            previous_state = current_state;

            (*fsm[current_state].state_function)();
        }
        else{
            /* serious error */
        }
    }
}




// Interrupt handler
void PORT5_IRQHandler(void) {
    /* Check which pins generated the interrupts */
    uint_fast16_t status = GPIO_getEnabledInterruptStatus(GPIO_PORT_P5);

    // clear interrupt flag
    GPIO_clearInterruptFlag(GPIO_PORT_P5, status);

    // check if we received P5.1 (button S1 pressed)
    if((status & GPIO_PIN1)){
        switch(current_state){
            case STATE_INIT:
                current_state = STATE_PLAY;
                break;

            case STATE_END:
                current_state = STATE_INIT;
                break;

            default:
                break;
        }
    }

}
