#include "TEMPERATURE_SENSOR_TASK.h"


const uint16_t NTC_TABLE[11] = {
    247, 297, 350, 406, 463, 512, 574, 626, 675, 720, 761
};

int16_t ntc_adc_to_celsius_fast(uint16_t adc) {
    
    if (adc <= NTC_TABLE[0]) {
        return 0;
    }

    if (adc >= NTC_TABLE[10]) {
        return 500;
    } 

    for (uint8_t i = 0; i < 10; i++) {
        if (adc >= NTC_TABLE[i] && adc <= NTC_TABLE[i + 1]) {
            int16_t base_temp = i * 50;
            int16_t delta_adc = adc - NTC_TABLE[i];
            int16_t step_adc  = NTC_TABLE[i + 1] - NTC_TABLE[i];
            return base_temp + ((delta_adc * 50) / step_adc);
        }
    }
    return 0;
}

void format_temp_ascii(int16_t temp_x10, char *buf) {
    if (temp_x10 < 0) temp_x10 = 0;

    uint8_t dozens  = (temp_x10 / 100) % 10;
    uint8_t units = (temp_x10 / 10) % 10;
    uint8_t decimals  = temp_x10 % 10;

    buf[0] = (dozens > 0) ? (dozens + '0') : ' ';
    buf[1] = units + '0';
    buf[2] = '.';
    buf[3] = decimals + '0';
    buf[4] = '\0';

}

void TEMPERATURE_SENSOR_TASK(void) {
    char TEMPERATURE_STRING_BUFFER[6]; 

    //PORTD |= (1 << PD2); 
    
    uint16_t ADC_RAW = ADC_READ(TEMPERATURE_SENSOR_PIN); 
    int16_t TEMP_CELSIUS_X10 = ntc_adc_to_celsius_fast(ADC_RAW);

    format_temp_ascii(TEMP_CELSIUS_X10, TEMPERATURE_STRING_BUFFER);

    LCD_CHANGE_CURSOR(lcd_row2_base_nibble, 5);
    LCD_WRITE_STRING(TEMPERATURE_STRING_BUFFER); 

    LCD_CHANGE_CURSOR(lcd_row2_base_nibble, 9);
    LCD_WRITE_STRING("\xDF" "C"); 

    uint8_t MOST_MEANINGFUL_BYTE  = (TEMP_CELSIUS_X10 >> 8) & 0xFF;
    uint8_t LEAST_MEANINGFUL_BYTE = TEMP_CELSIUS_X10 & 0xFF;

    USART_SEND(TEMPERATURE_MESSAGE);
    USART_SEND(MOST_MEANINGFUL_BYTE); 
    USART_SEND(LEAST_MEANINGFUL_BYTE);
    
}