#include "SystemState.h"
#include "Equipment.h"
#include <stdio.h>

SystemState system_state = STATE_IDLE;

const char *getStateName(SystemState state)
{
    switch (state)
    {
        case STATE_IDLE:
            return "IDLE";
        case STATE_INITIALIZING:
            return "INITIALIZING";
        case STATE_TESTING:
            return "TESTING"; 
        case STATE_COMPLETED:
            return "COMPLETED";
        case STATE_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}

int changeState(SystemState new_state)
{
    int allowed = 0;

    if (system_state == new_state)
    {
        return 1;
    }

    switch (system_state)
    {
        case STATE_IDLE:
            if (new_state == STATE_INITIALIZING){
			    allowed = 1;
			}
            break;

        case STATE_INITIALIZING:
            if ((new_state == STATE_TESTING) || (new_state == STATE_ERROR)){
			    allowed = 1;
			}
            break;

        case STATE_TESTING:
            if ((new_state == STATE_COMPLETED) || (new_state == STATE_ERROR)){
			    allowed = 1;
			}
            break;

        case STATE_COMPLETED:
            if ((new_state == STATE_IDLE) || (new_state == STATE_INITIALIZING)){
			    allowed = 1;
			}
            break;

        case STATE_ERROR:
            if (new_state == STATE_IDLE){
			    allowed = 1;
			}
            break;

        default:

            break;
    }

    if (allowed == 0)
    {
        printf("Invalid state transition.\n");

        return 0;
    }

    printf("[FSM] %s -> %s\n",
           getStateName(system_state),
           getStateName(new_state));

    system_state = new_state;
    return 1;
}

void showSystemState(void)
{
    printf("\n===== System State =====\n");

    printf("Current State: %s\n",getStateName(system_state));

}

void resetSystemState(void)
{
    if (system_state == STATE_INITIALIZING ||
        system_state == STATE_TESTING)
    {
        printf("System is busy.\n");

        return;
    }

    changeState(STATE_IDLE);
    tested = 0;
    printf("System state reset.");
}
