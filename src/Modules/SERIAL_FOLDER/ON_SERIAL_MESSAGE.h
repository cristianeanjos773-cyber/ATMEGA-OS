#pragma once 
#include <avr/io.h>
#include <Modules/utils/ControlElectricity.h>
#include <Modules/GLOBAL/PINS_DEFINITIONS.h>
#include <Modules/SERIAL_FOLDER/USART_DRIVE.h>
#include "Modules/SERIAL_FOLDER/SERIAL_COMMANDS_RECEIVED.h"
#include "Modules/SERIAL_FOLDER/USART_TASK_MESSAGES.h"

void ON_SERIAL_MESSAGE(char MESSAGE); 