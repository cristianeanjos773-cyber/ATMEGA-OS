#include <app.h>
#include <avr/delay.h>

int main(void) {
    APP_INIT(); 


    while (1) { 
       APP_TASK(); 
    }

    return 0; 
    
}