#pragma once 

#include "avr/io.h"
#include "stdint.h"
#include "avr/interrupt.h"
#include <avr/delay.h>
#include "Modules/utils/ControlElectricity.h"
#include "Modules/GLOBAL/PINS_DEFINITIONS.h"
#include "Modules/GLOBAL/GLOBAL_DEFINITIONS.h"
#include <Modules/I2C_DRIVER/I2C_DRIVER.h>

#define LCD_RS  (1 << 0)
#define LCD_RW  (1 << 1)
#define LCD_EN  (1 << 2)
#define LCD_BACKLIGHT (1 << 3)


#define lcd_8_bit_mode 0x30 
#define lcd_4_bit_mode 0x28
#define lcd_clear_display 0x01 
#define lcd_return_home 0x80 
#define lcd_display_on_cursor_off 0X0C
#define lcd_increment_cursor 0X06

#define lcd_row1_base_nibble 0x8 
#define lcd_row2_base_nibble 0xC 


void LCD_SEND_NIBBLE(uint8_t NIBBLE, uint8_t RS);
void LCD_SEND_BYTE(uint8_t DATA, uint8_t RS);
void LCD_COMMAND(uint8_t COMMAND);
void LCD_WRITE_CHAR(char CHARACTER);
void LCD_WRITE_STRING(char *STRING); 
void LCD_INIT(void);
void LCD_CHANGE_CURSOR(uint8_t LCD_ROW, uint8_t LCD_COLUMN); 
void LCD_TASK(void);