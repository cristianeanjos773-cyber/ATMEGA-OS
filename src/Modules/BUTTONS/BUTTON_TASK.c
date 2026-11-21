#include <Modules/BUTTONS/BUTTON_TASK.h>
#include <string.h> 
    
#define BUTTON_PRESSED 1 
#define BUTTON_NOT_PRESSED 0 

static BUTTON_CONFIG BUTTONS_ON_QUEUE[MAX_BUTTONS] = {}; 

uint8_t LOGGED_BUTTONS_NUM = 0;  

static uint8_t CHECK_BUTTON_ELECTRICITY(volatile uint8_t *PIN_REGISTER, uint8_t BUTTON_PIN) {
    
    if (PIN_REGISTER == NULL) {
        return BUTTON_NOT_PRESSED;
    }

    if (*PIN_REGISTER & (1 << BUTTON_PIN)) {
        return BUTTON_NOT_PRESSED; 
    }

    else {
        return BUTTON_PRESSED; 
    }

}

void BUTTONS_TASK(void) {
    //PUT_ELECTRICITY(&DEBUG_LED_PORT, DEBUG_LED_PIN);
    
    for (uint8_t i = 0; i < LOGGED_BUTTONS_NUM; i++) {

        BUTTON_CONFIG BUTTON = BUTTONS_ON_QUEUE[i];
               
        if (!CHECK_BUTTON_ELECTRICITY(BUTTON.PINx_REGISTER, BUTTON.BUTTON_PIN)) {
            continue; 
        }

        if (BUTTON.ACTIVE != BUTTON_ACTIVATED) {
            continue;
        }

        if (BUTTON.ON_BUTTON_PRESSED_FUNCTION != NULL) {
            BUTTON.ON_BUTTON_PRESSED_FUNCTION(); 
        }

    }
}

void ACTIVATE_BUTTON(BUTTON_CONFIG BUTTON) {
    
    for (uint8_t i = 0; i < MAX_BUTTONS; i++) {

        BUTTON_CONFIG ITERATED_BUTTON = BUTTONS_ON_QUEUE[i]; 

        if (ITERATED_BUTTON.ACTIVE == BUTTON_ACTIVATED) {
            continue;  
        }

        if (strcmp(ITERATED_BUTTON.BUTTON_NAME, BUTTON.BUTTON_NAME) == 0) {
            BUTTONS_ON_QUEUE[i].ACTIVE = BUTTON_ACTIVATED;       
        }

    }

}

void ADD_BUTTON(BUTTON_CONFIG BUTTON) {

    if (LOGGED_BUTTONS_NUM >= MAX_BUTTONS) {
        return; 
    } 
    
    BUTTONS_ON_QUEUE[LOGGED_BUTTONS_NUM] = BUTTON; 
    LOGGED_BUTTONS_NUM++; 
    


}

void DEACTIVATE_BUTTON(BUTTON_CONFIG BUTTON) {
    
    for (uint8_t i = 0; i < MAX_BUTTONS; i++) {

        BUTTON_CONFIG ITERATED_BUTTON = BUTTONS_ON_QUEUE[i]; 

        if (ITERATED_BUTTON.ACTIVE == BUTTON_ACTIVATED) {
            continue;  
        }

        if (strcmp(ITERATED_BUTTON.BUTTON_NAME, BUTTON.BUTTON_NAME) == 0) {
            BUTTONS_ON_QUEUE[i].ACTIVE = BUTTON_ACTIVATED;       
        }

    }

}