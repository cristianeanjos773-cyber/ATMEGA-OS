#include <Modules/BUTTONS/BUTTONS.h>

#define BUTTON_PRESSED 1 
#define BUTTON_NOT_PRESSED 0 

//uint8_t LOGGED_BUTTONS_NUM = 0;  

static uint8_t CHECK_BUTTON_ELECTRICITY(volatile uint8_t *PIN_REGISTER, uint8_t BUTTON_PIN) {
    
    if (*PIN_REGISTER & (1 << BUTTON_PIN)) {
        return BUTTON_NOT_PRESSED; 
    }

    else {
        return BUTTON_PRESSED; 
    }

}

void BUTTONS_TASK(void) {
    for (uint8_t i = 0; 1 < MAX_BUTTONS; i++) {
        BUTTON_CONFIG BUTTON = BUTTONS_ON_QUEUE[i];
               
        if (!CHECK_BUTTON_ELECTRICITY(BUTTON.PINx_REGISTER, BUTTON.BUTTON_PIN)) {
            return; 
        }

        void(*ON_BUTTON_PRESSED_FUNCTION)(void) = BUTTON.ON_BUTTON_PRESSED_FUNCTION; 
        ON_BUTTON_PRESSED_FUNCTION(); 

    }
}

void ACTIVATE_BUTTON(BUTTON_CONFIG BUTTON) {
    
    for (uint8_t i = 0; i < MAX_BUTTONS; i++) {

        BUTTON_CONFIG ITERATED_BUTTON = BUTTONS_ON_QUEUE[i]; 

        if (ITERATED_BUTTON.ACTIVE == BUTTON_ACTIVATED) {
            continue;  
        }

        if (ITERATED_BUTTON.BUTTON_NAME == BUTTON.BUTTON_NAME) {
            BUTTONS_ON_QUEUE[i].ACTIVE = BUTTON_ACTIVATED;      
        }

    }

}

void DEACTIVATE_BUTTON(BUTTON_CONFIG BUTTON) {
    
    for (uint8_t i = 0; i < MAX_BUTTONS; i++) {

        BUTTON_CONFIG ITERATED_BUTTON = BUTTONS_ON_QUEUE[i]; 

        if (ITERATED_BUTTON.ACTIVE == BUTTON_ACTIVATED) {
            continue;  
        }

        if (ITERATED_BUTTON.BUTTON_NAME == BUTTON.BUTTON_NAME) {
            BUTTONS_ON_QUEUE[i].ACTIVE = BUTTON_ACTIVATED;      
        }

    }

}