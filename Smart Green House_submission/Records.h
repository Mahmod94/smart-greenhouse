#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "stdbool.h"

#include <stdint.h>

//insert last , remove first , insert first , isfull

// Define the datetime structure with bit fields
typedef struct DateTime {
    volatile uint8_t hours : 5;   // 0-23, requires 5 bits
    volatile uint8_t minutes : 6; // 0-59, requires 6 bits
    volatile uint8_t seconds : 6; // 0-59, requires 6 bits
    volatile uint8_t days : 5;   // 0-23, requires 5 bits
    volatile uint8_t months : 6; // 0-59, requires 6 bits
    volatile uint16_t years : 11; // 0-99, requires 7 bits --- base year = 25
} DateTime;
extern DateTime date;



// Define the LinkedList structure
typedef struct Records {
    DateTime timeStamp;  // Using datetime structure
    float temperature;
    struct Records *next;
}Records;


extern float sum, sizeOfList;

bool isSameDate(DateTime a, DateTime b);
void calculateDailyaverageTemperature(Records *first, DateTime time_stamp, Records **min, Records **max, float *aver);
void insertLast(Records **first, Records *newTemp);
void removeFirst(Records **first);
void printRecords(Records *head);
void readSensor(Records **first,float temper, DateTime date1);
int listSize(Records *first);
bool isMember(Records **first,Records *el);
void removeElement(Records **first , Records *el);
void clearMemory(Records ** first);

float Aver(Records *first);