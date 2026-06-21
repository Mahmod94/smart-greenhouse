#include "PrintFunction.h"

char date_array[100];
void printDate(void)
{
// Using snprintf to format the date string with leading zeros for day, month, hours, minutes, and seconds
   
  snprintf(date_array, sizeof(date_array), "%02d/%02d/%04d %02d:%02d:%02d",
             date.days, date.months, date.years, date.hours, date.minutes, date.seconds);
    Write_Command_2_Display(0x01); //adress pointer
    Delay(11000);
    Write_Data_2_Display(0x00);
    Write_Data_2_Display(0x00);
    Write_Command_2_Display(0x24); //adress pointer
    int loop = 0;
    while ( date_array[loop]!='\0')
    {
       Write_Data_2_Display(date_array[loop]- 0x20);
       Write_Command_2_Display(0xC0); //adress pointer
       loop++;
    }
}

void print_Records(int daysCount)
{
    int numDays = (daysCount < 7) ? daysCount : 7;
    if (daysCount <= 0) {
        printString2Display("No Records Found", 16, 5, 3);
        return;
    }
    char buffer[40];
    for (int i = 0; i < numDays; i++) {
        int recordIndex = (index - numDays + i) % 7;
        if (recordIndex < 0) recordIndex += 7;  // wraparound if negative
        snprintf(buffer, sizeof(buffer), "Day%d Av:%.1f Max:%.1f Min:%.1f",
                 i + 1, AVERAGE[recordIndex], MAX[recordIndex].temperature, MIN[recordIndex].temperature);
        printString2Display(buffer, strlen(buffer), i + 1, 0);
    }
}

void menu(void)
{
    printString2Display("4- Time Configuration", 21, 2, 0);
    printString2Display("5- Access Measurements", 21, 3, 0);
    printString2Display("6- Set Temp Limits", 18, 4, 0);
    printString2Display("7- Toggle Fast Mode", 19, 5, 0);
    printString2Display("8- Show Temp Limits", 19, 6, 0);
    printString2Display("9- Show TimeStamp", 17, 7, 0);
    printString2Display("0- To go back", 13, 14, 0);
    printDate();
    print_light();
}

void printString2Display(char s[], int size, unsigned int row, unsigned int col)
{
  setPosition(row, col);
  for(int i = 0; i < size; i++)
  {
   convertAsci(s[i]);
  }
}

void print_timeStamp(void)
{
    if (index <= 0)
    {
        printString2Display("No Records Found", 16, 5, 3);
        return;
    }

    int numDays = (index < 7) ? index : 7;
    int startIndex = (index - numDays) % 7;
    if (startIndex < 0) startIndex += 7;

    char buffer[100];
    for (int i = 0; i < numDays; i++) 
    {
        int row = i * 2 + 1;
        int recordIndex = (startIndex + i) % 7;

        snprintf(buffer, sizeof(buffer), "Day%d Max:%04d/%02d/%02d %02d:%02d:%02d", i + 1, 
                 MAX[recordIndex].timeStamp.years, MAX[recordIndex].timeStamp.months, MAX[recordIndex].timeStamp.days,
                 MAX[recordIndex].timeStamp.hours, MAX[recordIndex].timeStamp.minutes, MAX[recordIndex].timeStamp.seconds);
        printString2Display(buffer, strlen(buffer), row, 0);

        snprintf(buffer, sizeof(buffer), "Day%d Min:%04d/%02d/%02d %02d:%02d:%02d", i + 1,
                 MIN[recordIndex].timeStamp.years, MIN[recordIndex].timeStamp.months, MIN[recordIndex].timeStamp.days,
                 MIN[recordIndex].timeStamp.hours, MIN[recordIndex].timeStamp.minutes, MIN[recordIndex].timeStamp.seconds);
        printString2Display(buffer, strlen(buffer), row + 1, 0);
    }
}
