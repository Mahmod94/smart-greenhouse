#pragma once
#include "main.h"

void Init_Display(void);

unsigned char Read_Status_Display(void);

void Write_Command_2_Display(unsigned char Command);

void Write_Data_2_Display(unsigned char Data);

void res(void);

void setPosition(unsigned int posX, unsigned int posY);

void convertAsci(unsigned char c);

