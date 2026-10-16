#include <avr/io.h> 
#include <Modules/OS_FOLDER/STATES_RELATED_FOLDER/SYSTEM_STATES_MANAGER.h>

SYSTEM_STATES SYSTEM_STATE = SYSTEM_IS_BOOTING; 

void (*STATE_FUNCTIONS[])(void) = {
    [SYSTEM_IS_BOOTING] = SYSTEM_BOOTING_func, 
    [SYSTEM_IS_RUNNING] = SYSTEM_RUNNING_func, 
    [SYSTEM_IS_READY] = SYSTEM_IS_READY_func, 
    [SYSTEM_FAULT] = SYSTEM_FAULT_func, 
    [SYSTEM_SLEEPING] = SYSTEM_SLEEPING_func, 
    [SYSTEM_RECOVERY] = SYSTEM_RECOVERY_func, 
}; 

uint8_t VALIDATE_STATE_CHANGE_REQUESTED(SYSTEM_STATES REQUESTED_STATE) {

    switch (REQUESTED_STATE) {
        
        case SYSTEM_IS_BOOTING:
        
            if (REQUESTED_STATE == SYSTEM_IS_READY) {
                break;
            }

            return 0; 


        case SYSTEM_IS_READY:
            
            if (REQUESTED_STATE == SYSTEM_IS_BOOTING) {
                break;
            }

            return 0; 

        case SYSTEM_IS_RUNNING:
            break; 

    }

    void (*STATE_FUNCTION)(void) = STATE_FUNCTIONS[REQUESTED_STATE]; 
    SYSTEM_STATE = REQUESTED_STATE; 
    STATE_FUNCTION(); 

    return 1;

}

SYSTEM_STATES SYSTEM_STATE_GETTER() {
    return SYSTEM_STATE; 
}