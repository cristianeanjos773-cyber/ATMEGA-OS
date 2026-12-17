#include <Modules/OLED_DISPLAY/OLED_DISPLAY.h> 
#include <stdlib.h> 

#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_PAGES (OLED_HEIGHT / 8)

static uint8_t OLED_FRAMEBUFFER[OLED_PAGES][OLED_WIDTH + 1];

static void OLED_SEND(uint8_t *DATA, uint8_t LENGTH) {
    while (!I2C_WRITE(OLED_DISPLAY_ADDRESS, DATA, LENGTH)) {}
    while (I2C_GET_STATE() != I2C_IDLE) {}
}

static void OLED_SET_WINDOW(uint8_t COL_START, uint8_t COL_END,  uint8_t PAGE_START, uint8_t PAGE_END) {
    
    uint8_t COMMANDS[] = {
        OLED_DISPLAY_COMMAND_HEXA,
        OLED_SET_COLUMN_ADDRESS_COMMAND, COL_START, COL_END,
        OLED_SET_PAGE_ADDRESS_COMMAND,   PAGE_START, PAGE_END        
    }; 

    OLED_SEND(COMMANDS, sizeof(COMMANDS)); 

}

void OLED_INIT() {

    _delay_ms(100);   
    
    static uint8_t OLED_INIT_COMMANDS[] = {
            OLED_DISPLAY_COMMAND_HEXA,
            OLED_DISPLAY_OFF_COMMAND,
            OLED_SET_CLOCK_DIV_COMMAND,       OLED_CLOCK_DIV_DEFAULT_VALUE,
            OLED_SET_MULTIPLEX_COMMAND,       OLED_MULTIPLEX_64_ROWS_VALUE,
            OLED_SET_DISPLAY_OFFSET_COMMAND,  OLED_NO_OFFSET_VALUE,
            OLED_SET_START_LINE_COMMAND,
            OLED_CHARGE_PUMP_COMMAND,         OLED_CHARGE_PUMP_ENABLE_VALUE,
            OLED_MEMORY_MODE_COMMAND,         OLED_HORIZONTAL_ADDRESSING_VALUE,
            OLED_SEGMENT_REMAP_COMMAND,
            OLED_COM_SCAN_REMAPPED_COMMAND,
            OLED_SET_COM_PINS_COMMAND,        OLED_COM_PINS_ALTERNATIVE_VALUE,
            OLED_SET_CONTRAST_COMMAND,        OLED_CONTRAST_VALUE,
            OLED_SET_PRECHARGE_COMMAND,       OLED_PRECHARGE_VALUE,
            OLED_SET_VCOMH_COMMAND,           OLED_VCOMH_VALUE,
            OLED_RESUME_FROM_RAM_COMMAND,
            OLED_NORMAL_DISPLAY_COMMAND,
            OLED_DISPLAY_ON_COMMAND
    };

    while (!I2C_WRITE(OLED_DISPLAY_ADDRESS, 
        OLED_INIT_COMMANDS, 
        sizeof(OLED_INIT_COMMANDS))
    ) {

    }; 

    while (I2C_GET_STATE() != I2C_IDLE) {}; 

}

void OLED_FRAME_BUFFER_INIT(void) {
    for (uint8_t PAGE = 0; PAGE < OLED_PAGES; PAGE++) {
        OLED_FRAMEBUFFER[PAGE][0] = OLED_DISPLAY_DATA_HEXA; 
    }
}


void OLED_CLEAR(void) {
    for (uint8_t PAGE = 0; PAGE < OLED_PAGES; PAGE++) {
        for (uint16_t x = 1; x <= OLED_WIDTH; x++) {   // pula o [0], que é o 0x40
            OLED_FRAMEBUFFER[PAGE][x] = 0;
        }
    }
    OLED_FLUSH();
}

void OLED_DRAW_PIXEL(int16_t X_AXIS, int16_t Y_AXIS, uint8_t ON) {
    
    if (X_AXIS < 0 || X_AXIS >= OLED_WIDTH || Y_AXIS < 0 || Y_AXIS >= OLED_HEIGHT) {
        return;
    }

    uint8_t MASK = (uint8_t)(1 << (Y_AXIS % 8));
    
    if (ON) { 
       OLED_FRAMEBUFFER[Y_AXIS / 8][X_AXIS + 1] |=  MASK;  
    }
    
    else {
        OLED_FRAMEBUFFER[Y_AXIS / 8][X_AXIS + 1] &= ~MASK;
    }

}

void OLED_DRAW_LINE(uint8_t START_X, uint8_t END_X, uint8_t START_Y, uint8_t END_Y) {
    
    int16_t DELTA_X =  abs(END_X - START_X);
    int16_t DELTA_Y = -abs(END_Y - START_Y);          
    int16_t STEP_X  = (START_X < END_X) ? 1 : -1;    
    int16_t STEP_Y  = (START_Y < END_Y) ? 1 : -1;    
    int16_t ERROR   = DELTA_X + DELTA_Y;

    while (1) {

        OLED_DRAW_PIXEL(START_X, START_Y, 1);

        if (START_X == END_X && START_Y == END_Y) {
            return; 
        }

        int16_t ERROR_2 = 2 * ERROR;

        if (ERROR_2 >= DELTA_Y) {
            ERROR += DELTA_Y; 
            START_X += STEP_X; 
        }

        if (ERROR_2 <= DELTA_Y) {
            ERROR += DELTA_X; 
            START_Y += STEP_Y; 
        }

    }
    
    
}


void OLED_FLUSH(void) {
    OLED_SET_WINDOW(0, OLED_WIDTH - 1, 0, OLED_PAGES - 1);
    for (uint8_t PAGE = 0; PAGE < OLED_PAGES; PAGE++) {
        OLED_SEND(OLED_FRAMEBUFFER[PAGE], OLED_WIDTH + 1);        
    }
}