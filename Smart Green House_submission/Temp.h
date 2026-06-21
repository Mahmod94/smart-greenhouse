#pragma once
#include "main.h"

extern bool globalFlag;

void Init_Temp(void);

void Measure_Temp(void);

void TC0_Handler(void);
