#include <Modules/OLED_DISPLAY/OLED_DISPLAY.h> 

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

void OLED_CLEAR(void) {

    static uint8_t PAGE[129];

    PAGE[0] = OLED_DISPLAY_DATA_HEXA;
    OLED_SET_WINDOW(0, 127, 0, 7);
        
    for (uint8_t i = 0; i < 8; i++) {
        OLED_SEND(PAGE, sizeof(PAGE));
    }

}

void OLED_DRAW_PIXEL(uint8_t X_AXIS, uint8_t Y_AXIS) {

    if (X_AXIS > 127 || Y_AXIS > 63) {
        return;
    }

    uint8_t PAGE = Y_AXIS / 8;  
    uint8_t Y_AXIS_BIT_MASK = (1 << (Y_AXIS % 8));
    uint8_t DATA[] = {OLED_DISPLAY_DATA_HEXA, Y_AXIS_BIT_MASK}; 

    OLED_SET_WINDOW(X_AXIS, X_AXIS, PAGE, PAGE);
    OLED_SEND(DATA, sizeof(DATA)); 

}