#pragma once
#include "system_sam3x.h" 
#include "at91sam3x8.h"
#include "stdbool.h"
#include "Records.h"
#include "stdlib.h"
#include "Keypad.h"
#include "PrintFunction.h"
#include "Disp.h"
#include "Temp.h"


#define PIO_AIMER (volatile uint32_t*) 0x400E14B0 // Additional Interrupt Mode Enable Register Address for PIOD 
#define PIO_ESR (volatile uint32_t*) 0x400E14C0 // Edge Select Register Address for PIOD 
#define PIO_FELLSR (volatile uint32_t*) 0x400E14D0 // Falling Edge/Low-Level Select Register Address for PIOD 
#define PIO_REHLSR (volatile uint32_t*) 0x400E14D4 // Rising Edge/High-Level Select Register Address for PIOD 
#define PIO_IER (volatile uint32_t*) 0x400E1440 // Interrupt Enable Register Address for PIOD
#define PIO_IFER (volatile uint32_t*) 0x400E1420
#define PIO_DIFSR (volatile uint32_t*) 0x400E1684
#define PIO_SCDR (volatile uint32_t*) 0x400E148C
#define PIOD_IRQn 16

extern Records MAX[7], MIN[7]; extern float AVERAGE[7];
extern int index;

float Measure_ADC(void);

void Init_ADC(void);

void print_timeStamp(void);

void Alarm(void);

void updateScreen(void);

void secondPassed(void);

void minutePassed(void);

void hourPassed(void);

void dayPassed(void);

void SetTempLimits(unsigned int cursor, unsigned int value);

void ShowTempLimits(unsigned int min,unsigned int max, int col, int row);

void drawTempLimitSettingView(unsigned int max, unsigned int min, int cursor);

void checkLightAndControlLED(void);

void turn_servo(int bpress);

void Init_PWM(void);

void fastMode(void);

     
void Waitms(int time);

void Delay(int Value);

void config(void);

void Set_Led(unsigned int nLed);

void SysTick_Handler();

void Blink_Led(void);

//void PIOD_Handler(void);

void Date_Increment(void);

void drawTimeSettingView(void) ;
 
void printCursor(unsigned int cursor);

void config_time(unsigned int cursor);

void print_light(void);

void GreenHouse(void);

void timePassed(void);

void reset_lightSystem(void);