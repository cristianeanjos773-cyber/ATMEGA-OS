#include <avr/io.h>
#include <stddef.h>

#define MAX_BUTTONS 16
#define BUTTON_ACTIVATED 1 
#define BUTTON_DEACTIVATED 0 

typedef struct {
    void(*ON_BUTTON_PRESSED_FUNCTION)(void);       
    volatile uint8_t *PINx_REGISTER;
    const char BUTTON_NAME;
    uint8_t BUTTON_PIN;
    uint8_t ACTIVE; // this is NOT about the button being physically pressed. but yes if it can be read by the BUTTON_TASK. 
} BUTTON_CONFIG; 

static BUTTON_CONFIG BUTTONS_ON_QUEUE[MAX_BUTTONS] = {}; 


void BUTTONS_TASK(void);  
void ACTIVATE_BUTTON(BUTTON_CONFIG BUTTON);
//void ADD_BUTTON(void);
void DEACTIVATE_BUTTON(BUTTON_CONFIG BUTTON);