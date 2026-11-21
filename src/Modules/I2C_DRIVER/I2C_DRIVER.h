#pragma once
#include "avr/io.h"
#include "stdint.h"
#include "avr/interrupt.h"
#include "Modules/utils/ControlElectricity.h"
#include "Modules/GLOBAL/PINS_DEFINITIONS.h"
#include "Modules/GLOBAL/GLOBAL_DEFINITIONS.h"

#define F_CPU 16000000UL
#define I2C_FREQUENCY 100000UL

#define I2C_START 0X08
#define I2C_REPEATED_START 0X10

#define I2C_WRITE_NACK_RECEIVED 0X20 
#define I2C_NACK_RECEVEID 0X30

#define I2C_WRITE_ACK_RECEIVED 0X18
#define I2C_ACK_RECEIVED 0X28 



void I2C_INIT(void); 
uint8_t I2C_WRITE(uint8_t ADDRESS, uint8_t* DATA, uint8_t LENGTH);

typedef enum {
    I2C_IDLE = 0, 
    I2C_STATE_ADDRESS, 
    I2C_STATE_WRITE_DATA,
    I2C_STATE_READ_DATA,
    I2C_STATE_STOP,
} I2C_STATE; 

typedef struct {
    uint8_t DEVICE_ADDRESS; 
    uint8_t *BUFFER;
    uint8_t LENGTH; 
    uint8_t INDEX; 
    I2C_STATE STATE; 
    uint8_t IS_READING; 
}  I2C_TRANSACTION; 

uint8_t I2C_GET_STATE(void); 