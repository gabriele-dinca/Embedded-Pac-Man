#ifndef __STATE_MACHINE_H__
#define __STATE_MACHINE_H__


// ************************ Definitions ************************

// States Enum
typedef enum {
    STATE_INIT,
    STATE_PLAY,
    STATE_END,
    NUM_STATES
} State_t;


// State Machine Struct
typedef struct {
    State_t state;
    void (*state_function)(void);
} StateMachine_t;


extern State_t current_state;
extern StateMachine_t fsm[];



// ************************ Functions ************************

void fn_INIT(void);
void fn_PLAY(void);
void fn_END(void);

void state_machine(void);




#endif /* __STATE_MACHINE_H__ */
