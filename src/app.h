#pragma once 

#include <Modules/ADC/ADC.h>
#include <Modules/BUZZERS/BUZZER_TASK.h>
#include <Modules/SERIAL_FOLDER/USART_DRIVE.h>
#include <Modules/GLOBAL/TASK_SCHEDULER.h>
#include <Modules/GLOBAL/PINS_DEFINITIONS.h>
#include <Modules/utils/ControlDDR.h>
#include <Modules/utils/ControlElectricity.h>
#include <Modules/OLED_DISPLAY/OLED_DISPLAY.h> 

#include <Modules/BUTTONS/PHYSICAL_BUTTONS/WHITE_BUTTON1.h>
#include <Modules/BUTTONS/PHYSICAL_BUTTONS/BLUE_BUTTON1.h>
#include <Modules/BUTTONS/PHYSICAL_BUTTONS/RED_BUTTON1.h>

#include <Modules/OS_FOLDER/STATES_RELATED_FOLDER/SYSTEM_STATES_MANAGER.h>
#include <Modules/LCD/LCD.h>
#include <Modules/OLED_DISPLAY/OLED_DISPLAY.h> 

void APP_INIT(); 
void APP_TASK(); 
