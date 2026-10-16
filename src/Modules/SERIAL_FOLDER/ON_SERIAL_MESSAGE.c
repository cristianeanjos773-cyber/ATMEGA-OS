#include "ON_SERIAL_MESSAGE.h"

//void (*TOKEN_DISPATCH_TABLE[])(void) = {}; 

void ON_SERIAL_MESSAGE(char MESSAGE) {

    uint8_t TOKEN = (uint8_t)MESSAGE;
    USART_SEND(COMMUNICATION_SUCCESS);   

}