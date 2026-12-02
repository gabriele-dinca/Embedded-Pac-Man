#include "game_timer.h"
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>


// ************************ Definitions ************************

/*
 * ACLK = 32,768 kHz = 32768 Hz
 * This means 32768 increments per second
 * TIMER_PERIOD / 32768 = REFRESH_RATE
 * */
#define TIMER_PERIOD 4916 // 1 Tick = 150ms


/* Timer_A UpMode Configuration Parameter */
const Timer_A_UpModeConfig upConfig = {
        TIMER_A_CLOCKSOURCE_ACLK,               // ACLK Clock Source
        TIMER_A_CLOCKSOURCE_DIVIDER_1,          // ACLK/1 = 32,768 kHz
        TIMER_PERIOD,                           // Configured above
        TIMER_A_TAIE_INTERRUPT_DISABLE,         // Disable Timer interrupt
        TIMER_A_CCIE_CCR0_INTERRUPT_ENABLE ,    // Enable CCR0 interrupt
        TIMER_A_DO_CLEAR                        // Clear value
};


volatile uint16_t elapsedTime;



// ************************ Functions ************************

void gameTimerInit(void) {
    /* Configuring P1.0 as output */
    GPIO_setAsOutputPin(GPIO_PORT_P1, GPIO_PIN0);
    GPIO_setOutputLowOnPin(GPIO_PORT_P1, GPIO_PIN0);

    /* Configuring Timer_A1 for Up Mode */
    Timer_A_configureUpMode(TIMER_A1_BASE, &upConfig);

    /* Enabling interrupts */
    //Interrupt_enableSleepOnIsrExit();
    Interrupt_enableInterrupt(INT_TA1_0);

}




void gameTimerStart(void) {
    // Clearing the timer and elapsed time
    Timer_A_stopTimer(TIMER_A1_BASE);
    Timer_A_clearTimer(TIMER_A1_BASE);

    elapsedTime = 0;

    // Removing any excess interrupts and starting the timer
    Timer_A_clearCaptureCompareInterrupt(TIMER_A1_BASE, TIMER_A_CAPTURECOMPARE_REGISTER_0);
    Timer_A_startCounter(TIMER_A1_BASE, TIMER_A_UP_MODE);
}




uint16_t getElapsedTime(void) {
    return elapsedTime;
}




// Timer A1 Handler for gameTick
void TA1_0_IRQHandler(void) {
    GPIO_toggleOutputOnPin(GPIO_PORT_P1, GPIO_PIN0);
    Timer_A_clearCaptureCompareInterrupt(TIMER_A1_BASE, TIMER_A_CAPTURECOMPARE_REGISTER_0);

    elapsedTime ++;
}
