#include <Modules/LCD/LCD.h>

#define LCD_ADDRESS 0x27

static uint8_t LCD_BUFFER[6];

static void LCD_WAIT_IDLE(void) {
    while (I2C_GET_STATE() != I2C_IDLE) { }
}

static void LCD_BUILD_NIBBLE(uint8_t NIBBLE, uint8_t RS, uint8_t *BUFFER) {
    uint8_t DATA = (NIBBLE & 0xF0) | LCD_BACKLIGHT;

    if (RS) {
        DATA |= LCD_RS;
    }

    BUFFER[0] = DATA;
    BUFFER[1] = DATA | LCD_EN;
    BUFFER[2] = DATA;

}

static void LCD_TRANSMIT(uint8_t LENGTH) {
    while (!I2C_WRITE(LCD_ADDRESS, LCD_BUFFER, LENGTH)) { }
    LCD_WAIT_IDLE();
}

void LCD_SEND_NIBBLE(uint8_t NIBBLE, uint8_t RS) {
    LCD_WAIT_IDLE();                                   
    LCD_BUILD_NIBBLE(NIBBLE, RS, &LCD_BUFFER[0]);
    LCD_TRANSMIT(3);
}

void LCD_SEND_BYTE(uint8_t DATA, uint8_t RS) {
    LCD_WAIT_IDLE();
    LCD_BUILD_NIBBLE(DATA & 0xF0, RS, &LCD_BUFFER[0]);
    LCD_BUILD_NIBBLE(DATA << 4, RS, &LCD_BUFFER[3]);
    LCD_TRANSMIT(6);
}

void LCD_COMMAND(uint8_t COMMAND) {
    LCD_SEND_BYTE(COMMAND, 0);
    if (COMMAND <= 0x03) {                            
        _delay_ms(2);
    }
}

void LCD_WRITE_CHAR(char CHARACTER) {
    LCD_SEND_BYTE((uint8_t) CHARACTER, 1);
}

void LCD_WRITE_STRING(char *STRING) {
    while (*STRING != '\0') {
        LCD_WRITE_CHAR(*STRING); 
        STRING++;
    }
}
 

void LCD_INIT(void) {

    _delay_ms(50);
    LCD_SEND_NIBBLE(lcd_8_bit_mode, 0);
    _delay_ms(5);
    LCD_SEND_NIBBLE(lcd_8_bit_mode, 0);
    _delay_ms(1);
    LCD_SEND_NIBBLE(lcd_8_bit_mode, 0);
    _delay_ms(1);
    LCD_SEND_NIBBLE(lcd_4_bit_mode, 0);                         
    _delay_ms(1);

    LCD_COMMAND(lcd_4_bit_mode);                                 
    LCD_COMMAND(lcd_display_on_cursor_off);                                
    LCD_COMMAND(lcd_increment_cursor);                         
    LCD_COMMAND(lcd_clear_display);                         

}

#define lcd_column_maximum 15 

void LCD_CHANGE_CURSOR(uint8_t LCD_ROW, uint8_t LCD_COLUMN) {
    
    if (LCD_ROW != lcd_row1_base_nibble && LCD_ROW != lcd_row2_base_nibble) {
        return; 
    }

    if (LCD_COLUMN > lcd_column_maximum) {
        return; 
    }
    
    uint8_t WISHED_ROW_ANDCOLUMN = (LCD_ROW << 4) | (LCD_COLUMN & 0X0F); 

    LCD_COMMAND(WISHED_ROW_ANDCOLUMN);

}

void LCD_TASK(void) {
    
}