#pragma once 
#include <avr/io.h> 
#include <Modules/GLOBAL/PINS_DEFINITIONS.h>
#include <Modules/BUZZERS/BUZZER_TASK.h>

#define BIT_LED1 (1 << PB0) // Meio (g)
#define BIT_LED2 (1 << PB1) // Base (d)
#define BIT_LED3 (1 << PB2) // Superior Esquerdo (f)
#define BIT_LED4 (1 << PB3) // Topo (a)
#define BIT_LED5 (1 << PB4) // Superior Direito (b)
#define BIT_LED6 (1 << PB5) // Inferior Direito (c)
#define BIT_LED7 (1 << 6)   // Inferior Esquerdo (e) 

#define Display0_Number (BIT_LED3 | BIT_LED4 | BIT_LED5 | BIT_LED6 | BIT_LED7 | BIT_LED1)
#define Display1_Number (BIT_LED5 | BIT_LED6) 
#define Display2_Number (BIT_LED1 | BIT_LED2 | BIT_LED4 | BIT_LED5 | BIT_LED7)
#define Display3_Number (BIT_LED1 | BIT_LED2 | BIT_LED4 | BIT_LED5 | BIT_LED6)
#define Display4_Number (BIT_LED2 | BIT_LED3 | BIT_LED5 | BIT_LED6)
#define Display5_Number (BIT_LED1 | BIT_LED2 | BIT_LED3 | BIT_LED4 | BIT_LED6)
#define Display6_Number (BIT_LED1 | BIT_LED2 | BIT_LED3 | BIT_LED4 | BIT_LED6 | BIT_LED7)
#define Display7_Number (BIT_LED4 | BIT_LED5 | BIT_LED6) 
#define Display8_Number (BIT_LED1 | BIT_LED2 | BIT_LED3 | BIT_LED4 | BIT_LED5 | BIT_LED6 | BIT_LED7)
#define Display9_Number (BIT_LED1 | BIT_LED2 | BIT_LED3 | BIT_LED4 | BIT_LED5 | BIT_LED6)

void CHANGE_DISPLAY(uint8_t NUMBER); 
void MONITOR_TASK(); 