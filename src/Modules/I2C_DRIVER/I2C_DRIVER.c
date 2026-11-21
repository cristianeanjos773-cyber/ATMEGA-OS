#include "I2C_DRIVER.h"


#define TWCR_BITS_TURN_ON ((1 << TWINT) | (1 << TWEN) | (1 << TWIE))
#define TWCR_BITS_TURN_OFF (~((1 << TWINT) | (1 << TWEN) | (1 << TWIE)))

#define TWCR_BITS_START ((1 << TWINT) | (1 << TWSTA) | (1 << TWEN) | (1 << TWIE))
#define TWCR_BITS_STOP ((1 << TWINT) | (1 << TWSTO) | (1 << TWEN) | (1 << TWIE))

static volatile I2C_TRANSACTION CURRENT_XFER;

void I2C_INIT(void) {
    TWCR |= (1 << TWEN); 
    TWBR = (F_CPU / I2C_FREQUENCY - 16) / 2;
    TWSR &= ~((1 << TWPS1) | (1 << TWPS0));
    TWCR = (1 << TWEN) | (1 << TWIE);
}

uint8_t I2C_WRITE(uint8_t ADDRESS, uint8_t* DATA, uint8_t LENGTH) {

    if (CURRENT_XFER.STATE != I2C_IDLE) {
        return 0; 
    }

    while (TWCR & (1 << TWSTO)) {}  

    CURRENT_XFER.DEVICE_ADDRESS = ADDRESS;
    CURRENT_XFER.BUFFER = DATA; 
    CURRENT_XFER.LENGTH = LENGTH; 
    CURRENT_XFER.INDEX = 0; 
    CURRENT_XFER.STATE = I2C_STATE_ADDRESS;

    TWCR = TWCR_BITS_START; 
    
    return 1; 

}

ISR(TWI_vect) {
    
  uint8_t I2C_STATUS = TWSR & 0XF8;  
  switch (I2C_STATUS) {

    case I2C_START:
        case I2C_REPEATED_START:
            
            if (CURRENT_XFER.STATE == I2C_STATE_ADDRESS) {
                TWDR = (CURRENT_XFER.DEVICE_ADDRESS << 1); 
                CURRENT_XFER.STATE = I2C_STATE_WRITE_DATA; 
                TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWIE);                 
            }

            else {
                TWCR = TWCR_BITS_STOP;
                CURRENT_XFER.STATE = I2C_IDLE;
            }

            break; 

    case I2C_WRITE_ACK_RECEIVED:
        case I2C_ACK_RECEIVED:
            
            if (CURRENT_XFER.INDEX < CURRENT_XFER.LENGTH) {
                TWDR = CURRENT_XFER.BUFFER[CURRENT_XFER.INDEX++];  
                TWCR = TWCR_BITS_TURN_ON; 
            } 
            
            else { // if theres no more messages to pass 
                TWCR = TWCR_BITS_STOP;  
                CURRENT_XFER.STATE = I2C_STATE_STOP; 
                CURRENT_XFER.STATE = I2C_IDLE; 
            }

            break;
    
    case I2C_NACK_RECEVEID:
        case I2C_WRITE_NACK_RECEIVED:
            TWCR = TWCR_BITS_STOP;
            CURRENT_XFER.STATE = I2C_STATE_STOP;  
            CURRENT_XFER.STATE = I2C_IDLE;  
        break; 

  
  default: 
        CURRENT_XFER.STATE = I2C_IDLE;
        TWCR = TWCR_BITS_STOP;  
        CURRENT_XFER.STATE = I2C_IDLE;
    break;

  }

}

uint8_t I2C_GET_STATE(void) {
    return CURRENT_XFER.STATE; 
}