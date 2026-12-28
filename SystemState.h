#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

typedef enum
{
    STATE_IDLE,
	STATE_INITIALIZING,
	STATE_TESTING,
	STATE_COMPLETED,
	STATE_ERROR

} SystemState;


extern SystemState system_state;

const char *getStateName(SystemState state);

int changeState(SystemState new_state);

void showSystemState(void);

void resetSystemState(void);

#endif
