#include <Modules/7SEGMENT_DISPLAY/7SEGMENT_DISPLAY.h>

uint8_t NUMBERS_MAPPED_TO_LED[11] = {
    [0] = Display0_Number, 
    [1] = Display1_Number, 
    [2] = Display2_Number, 
    [3] = Display3_Number, 
    [4] = Display4_Number, 
    [5] = Display5_Number, 
    [6] = Display6_Number,
    [7] = Display7_Number,  
    [8] = Display8_Number, 
    [9] = Display9_Number, 
};

void CHANGE_DISPLAY(uint8_t NUMBER) {
    
    if (NUMBER > 9) {
        return; 
    }

    uint8_t SEGMENTS = ~NUMBERS_MAPPED_TO_LED[NUMBER]; 

    PORTB = (PORTB & 0b11000000) | (SEGMENTS & 0b00111111);

    if (SEGMENTS & (1 << 6)) {
        //PORTD |= (1 << PD3); 
    } else {
        //PORTD &= ~(1 << PD3);
    }

}

void MONITOR_TASK() {
    static uint8_t number = 0;

    if (number > 9) {
        number = 0; 
    }

 //PUT_ELECTRICITY(&DEBUG_LED_DDR, DEBUG_LED_PIN);
  CHANGE_DISPLAY(number++); 
  BUZZER_DEFINE_TASK(BUZZER_SLOW_BIP, 0, BUZZER_MODE_BIP);
  BUZZER_DEFINE_TASK(BUZZER_SLOW_BIP, 1, BUZZER_MODE_BIP);

}