#pragma once 

#include <avr/io.h>
#include <Modules/utils/ControlElectricity.h>
#include <Modules/GLOBAL/PINS_DEFINITIONS.h>
#include <Modules/BUTTONS/BUTTON_TASK.h>
#include <Modules/GLOBAL/TASK_SCHEDULER.h>

void BLACK_BUTTON_INIT(void);
void ON_BLACK_BUTTON_PRESSED(void); 
