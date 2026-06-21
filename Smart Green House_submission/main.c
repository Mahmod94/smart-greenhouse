#include "main.h"

int counter = 0;
volatile uint32_t  A, B;
short counterDiv = 1000;
double temp = 1;
bool fastModeflag = false, calAverFlag = false;

DateTime date = {0, 0, 0, 1, 1, 2025};
DateTime d = {0,0,0,0,0,0};
float averagee = 0.0;

Records MAX[7], MIN[7]; float AVERAGE[7];
int index = 0;
int keyPad = 0;
unsigned int maxTemp = 99,  minTemp = 0;

Records* tempRecords = NULL, *max = NULL, *min = NULL;
unsigned int mode = 0, cursor = 0, lightMinutes = 0, darkMinutes = 0, lightSystemMinutes = 0;
float lightHours = 0, darkHours = 0, lightSystemHours = 0;
bool secondFlag = false, minuteFlag = false,  hourFlag = false, dayFlag = false,  tempoflag = 0, lightState = false, 
ledStateB = false, turnServo = true, menuFlag = false;
static int cursorTime = 0;

int main()
{
    fastMode();
    SystemInit();
    SysTick_Config((int) (SystemCoreClock * 0.001));
    config();
    Init_Display();
    Init_Temp();
    Init_PWM();
    Write_Data_2_Display(0x00);
    Write_Data_2_Display(0x00);
    Write_Command_2_Display(0x24);

while (1)
{
  updateScreen();
  GreenHouse();
}

  return 0;
}

int simTimeCarry = 0;
void SysTick_Handler() {
    counter++;
    if (counter % counterDiv == 0) {
      if (fastModeflag)
      {
        date.seconds++;
        simTimeCarry += 8;
        if (simTimeCarry >= 10)
        {
          date.seconds++;
          simTimeCarry -= 10;
        }
      }        
      else
        date.seconds++;
       secondFlag = true;
    }
        if (date.seconds > 59) {
            date.minutes++;
            minuteFlag = true;
            if (lightState == true)
             lightMinutes++; 
            else if (ledStateB == true)
              lightSystemMinutes++;
            else
             darkMinutes++;
            tempoflag = 1;
            date.seconds = 0;   
        }
        if (date.minutes >= 59) {
            date.hours++;
            hourFlag = true;
            date.minutes = 0;

            if (date.hours == 6 || date.hours == 22)
              turnServo = true;            
        }
        if (date.hours >= 24) {
            date.days++;
            calAverFlag = true;
            dayFlag = true;
            date.hours = 0;
            Date_Increment();
        }
    }


void Set_Led(unsigned int nLed)
{
  //Enable clock in the PMC register for the PIO-block
  (*AT91C_PMC_PCER) = (1<<14);
  
  //Enable PIO control for the pin (set bit in PIO_PER)
  (*AT91C_PIOD_PER) = (1<<3);
  (*AT91C_PIOD_PER) = (1<<9);
  
  //Disable the pullup resistor (set bit in PIO_PUDR)
  (*AT91C_PIOD_PPUDR) = (1<<3);
  (*AT91C_PIOD_PPUDR) = (1<<9);
  
  //Enable pin output (set bit in PIO_OER)
  (*AT91C_PIOD_OER) = (1<<3);
  (*AT91C_PIOD_OER) = (1<<9);
  
  //Control the pin voltage by writing to the PIO_SODR and PIO_CODR registers
  if (nLed == 1)
  {
    (*AT91C_PIOD_SODR) = AT91C_PIO_PD3;
  }
else
  {
    (*AT91C_PIOD_CODR) = AT91C_PIO_PD3;
  }
}

void Date_Increment(void)
{   
  switch (date.months)   
  {
  case 4: case 6: case 9: case 11:
    if (date.days > 30)        
    {         
      date.months++;
      date.days = 1;
    }
    break;
  case 2:
    if (((date.years % 4 == 0 && date.years % 100 != 0) || date.years % 400 == 0))
    {  
      if (date.days > 29)  
      {
        (date.months)++;
        date.days = 1;
      }
    }
    else
    {  
      if (date.days > 28)
      {
        (date.months)++;
        date.days = 1;
      }
    }
    break;
  case 1: case 3: case 5: case 7: case 8: case 10: case 12:
    if (date.days > 31)
    {   
      (date.months)++;
      date.days = 1;
    }
    break;
    }
  if (date.months > 12)
    {
    (date.years)++;
    date.months = 1;
  }
}

void config(void) {
    (*AT91C_PMC_PCER) = (1 << 14) | (1 << 13) | (1 << 12) | (1 << 11) | (1<<27); //enable piod, pioc, pioa    
    (*AT91C_PIOC_PER) = (1 << 19) | (1 << 18) | (1 << 17) | (1 << 16) | (1 << 15) | (1 << 14) | (1 << 13) | (1 << 12) | (1 << 2) | (1 << 0);
    (*AT91C_PIOC_PPUDR) = (1 << 19) | (1 << 18) | (1 << 17) | (1 << 16) | (1 << 15) | (1 << 14) | (1 << 13) | (1 << 12) | (1 << 2) | (1 << 0);
    (*AT91C_PIOC_OER) = (1<<18);
    (*AT91C_PIOA_PER) = (1 << 3) | (1 << 4);
    (*AT91C_PMC_PCER1) = (1<<5); //activate ADC
    (*AT91C_PIOD_PER) = (1 << 0) | (1 << 2);
    (*AT91C_PIOD_OER) = (1 << 2) | (1 << 0);// enable output oe bus
    (*AT91C_PIOC_PER) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9);
    (*AT91C_PIOB_PER) = (1 << 25) | (1 << 17);
    (*AT91C_ADCC_CR) = (1 << 1); // Start ADC conversion
}

void Delay(int Value) {
    int i;
    for (i = 0; i < Value; i++) {
        asm("nop");
    }
}

void Waitms(int time) {
  time = counter + time;
  while(counter<=time) {}
  return ;
}

void fastMode(void)
{
   fastModeflag = (!fastModeflag);
   if (!fastModeflag){
    counterDiv = 1000;
   }
   else if(fastModeflag)
   {
    counterDiv = 1;
   }
}

void hourPassed(void)
{
  if (hourFlag == true)
  {
    if ((mode < 4 || mode > 9) && mode != 13 )
    {print_light();}
    calculateDailyaverageTemperature(tempRecords, date , &min, &max, &averagee);
    hourFlag = false;
  }
  
}

void dayPassed(void)
{
  if(dayFlag == true)
  {
     calculateDailyaverageTemperature(tempRecords, date , &min, &max, &averagee);
     MAX[index%7] = *max;
     MIN[index%7] = *min;
     AVERAGE[index%7] = Aver(tempRecords);
     index++;
     clearMemory(&tempRecords);
     lightMinutes = 0;
     darkMinutes = 0;
     lightSystemMinutes = 0;
     lightSystemHours = 0;
     free(max); free(min);
     max = malloc(sizeof(Records));
     min = malloc(sizeof(Records));
     if (mode == 9)
     {
       res();
       print_timeStamp();
     }
     dayFlag = false;
  }
}

void Alarm(void)
{
  if (temp <= minTemp || temp >= maxTemp)
  {
    res();
    printString2Display("Alarm...", 8, 3, 2);
    printString2Display("Reset Temperature Limits...", 24, 5, 2);
    printString2Display("Press 6 To Reset...", 18, 7, 2);
    while (mode != 6)
    {
      timePassed();
      mode = 13;
      keyPad = ReadKeypad();
      if (keyPad == 6)
      {mode = keyPad;}
    }
  }
}

void updateScreen(void)
{
  if (mode != 6)
    Alarm();
  timePassed();
}

void SetTempLimits(unsigned int cursor, unsigned int value)
{
  char maxBuffer[13], minBuffer[12];
  switch (cursor)
  {
    case 1:
    maxTemp = value % 10;
    break;
    case 2: 
    maxTemp += (value % 10) * 10;
    snprintf(maxBuffer, sizeof(maxBuffer), "Maximium: %d ", maxTemp);
    printString2Display(maxBuffer, sizeof(maxBuffer), 7, 0);
    break;
    case 3:
     minTemp = value % 10;
    break;
    case 4:
    minTemp +=(value%10) * 10;
     snprintf(minBuffer, sizeof(minBuffer), "Minimum: %d ", minTemp);
    printString2Display(minBuffer, sizeof(minBuffer), 9, 0);
    printString2Display("Press 0 to go back", 18, 13, 0);
  default:
    break;  
  }
}

void ShowTempLimits(unsigned int min,unsigned int max, int col, int row)
{
  char arrayMaxMin[30];
  snprintf(arrayMaxMin, sizeof(arrayMaxMin), "Max Limit: %d Min Limit: %d", max, min);

  printString2Display(arrayMaxMin, 27, 4, 0);
}

void secondPassed(void)
{
  if(secondFlag == true )
  {
    if (!fastModeflag)
    {
      printDate();
    }
    secondFlag = false;
  }
}

void minutePassed(void)
{
  if ( minuteFlag == true)
  {
    if(tempoflag)
  {
  Measure_Temp();
  Waitms(6);
  if(globalFlag == 1)
   {
    B = (*AT91C_TC0_RB);
    A = (*AT91C_TC0_RA);
    temp = ((double)(B - A ) / 210) - 273.15;
    globalFlag = 0;
   }
  readSensor(&tempRecords, temp ,date);
  tempoflag = 0;
  }
  checkLightAndControlLED();
              if (fastModeflag && date.minutes % 10 == 0)
                printDate();
  }
}

void checkLightAndControlLED(void) {
    double lightValue = Measure_ADC();
    if (date.hours >= 6 && date.hours < 22)
    {
      if(turnServo)
      {
        turn_servo(9);
        turnServo = false;
      }
      if (lightValue <= 0.4) {
        Set_Led(0);  // Light is sufficient ? turn OFF LED
        ledStateB = false;
        lightState = true;
      } else {
           Set_Led(1);  // Light is low ? turn ON LED
           ledStateB = true;
          lightState = false;
      }
    } else
      {
        lightState = false;
        Set_Led(0);
        ledStateB = false;
        if (lightValue >= 0.4)
        {
          if (turnServo)
          {
            turn_servo(1);
            turnServo = false;
          }
      }
}
}

void Init_ADC(void) {
  (*AT91C_ADCC_MR) = (2 << 10);
(*AT91C_PIOA_PPUDR) = (1<<4);
  (*AT91C_PIOA_ODR) = (1<<4);
}
  
float Measure_ADC(void) {
  (*AT91C_ADCC_CHER) = (1<<2);
  (*AT91C_ADCC_CR) = (1<<1);
  while(!(*AT91C_ADCC_SR) & AT91C_ADC_DRDY);
  unsigned int value = ((*AT91C_ADCC_LCDR) & (0xFFF)); 
  return  (value * 3.3)/4095.0;
}

void Init_PWM(void) {
   (*AT91C_PMC_PCER1) = (1<<4); //activate PWM 
   (*AT91C_PIOB_PDR) = (1<<17); // disable controll of pin
   (*AT91C_PIOB_ABMR) = (1<<17); // give controll of pin to peripheral B
   (*AT91C_PWMC_ENA) = (1<<1); //Enable channel 0
   (*AT91C_PWMC_CH1_CMR) = 5; // set prescaler
   (*AT91C_PWMC_CH1_CPRDR) = (64000); // period
   (*AT91C_PWMC_CH1_CDTYR) = (3200); // Duty cycle
   turn_servo(1);
}

void turn_servo(int bpress)
{
  if(bpress >=1 && bpress <= 12 )
    (*AT91C_PWMC_CH1_CDTYUPDR) = bpress * 297 + 1800;
  else (*AT91C_PWMC_CH1_CDTYUPDR) = 1830; // period  
}

void drawTimeSettingView(void)
{
    char buffer[25];
    snprintf(buffer, sizeof(buffer), "%02d/%02d/%04d %02d:%02d:%02d", 
             d.days, d.months, d.years, d.hours, d.minutes, d.seconds);
    printString2Display("Set Time DD/MM/YYYY hh:mm:ss", 30, 1, 0);
    printString2Display(buffer, strlen(buffer), 3, 0);
}

void printCursor(unsigned int cursor) {
    // Each cursor value corresponds to a specific column
    int col = 0;
    switch (cursor) {
        case 0: col = 0; break;   // D1
        case 1: col = 1; break;   // D2
        case 2: col = 3; break;   // M1
        case 3: col = 4; break;   // M2
        case 4: col = 6; break;   // Y1
        case 5: col = 7; break;   // Y2
        case 6: col = 8; break;   // Y3
        case 7: col = 9; break;   // Y4
        case 8: col = 11; break;  // H1
        case 9: col = 12; break;  // H2
        case 10: col = 14; break; // M1
        case 11: col = 15; break; // M2
        case 12: col = 17; break; // S1
        case 13: col = 18; break; // S2
        default: return;
    }
    setPosition(3, col);  // Row 3, under date/time line
    convertAsci('_');
}

void config_time(unsigned int cursor)
{
  if (keyPad == 11)
    keyPad = 0;
  
  switch (cursor) {
            case 0: 
              d.days = (d.days % 10) + keyPad * 10; 
              break;
            case 1: 
                d.days = (d.days / 10) * 10 + keyPad;
                {
                    int maxDay = 31;
                    if (d.months == 2) {
                        bool leap = (d.years % 4 == 0 && d.years % 100 != 0) || (d.years % 400 == 0);
                        maxDay = leap ? 29 : 28;
                    } else if (d.months == 4 || d.months == 6 || d.months == 9 || d.months == 11) {
                        maxDay = 30;
                    }
                    if (d.days < 1) d.days = 1;
                    if (date.days > maxDay) d.days = maxDay;
                }
                break;

            case 2: d.months = (d.months % 10) + keyPad * 10; break;
            case 3: 
                d.months = (d.months / 10) * 10 + keyPad;
                if (d.months < 1) d.months = 1;
                if (d.months > 12) d.months = 12;
                break;
            case 4: d.years = (d.years % 1000) + keyPad * 1000; break;
            case 5: d.years = (d.years % 100) + (d.years / 1000) * 1000 + keyPad * 100; break;
            case 6: d.years = (d.years % 10) + (d.years / 100) * 100 + keyPad * 10; break;
            case 7: d.years = (d.years / 10) * 10 + keyPad; break;
            case 8: 
              d.hours = (d.hours % 10) + keyPad * 10; break;
            case 9:
                d.hours = (d.hours / 10) * 10 + keyPad;
                if (d.hours > 23) d.hours = 23;
                break;
            case 10: d.minutes = (d.minutes % 10) + keyPad * 10; break;
            case 11:
                d.minutes = (d.minutes / 10) * 10 + keyPad;
                if (d.minutes > 59) d.minutes = 59;
                break;
            case 12: d.seconds = (d.seconds % 10) + keyPad * 10; break;
            case 13:
                d.seconds = (d.seconds / 10) * 10 + keyPad;
                if (d.seconds > 59) d.seconds = 59;
              cursor--;
                break;
        }
}

void print_light(void)
{
    char lightArray[25];
    char lightSys[25];
    char darkArray[25];
    darkHours = darkMinutes / 60.0;
    lightHours = lightMinutes / 60.0;
    if (lightSystemMinutes >= 60)
      lightSystemHours = lightSystemMinutes / 60.0;
    snprintf(darkArray, sizeof(darkArray), "Dark Hours: %.2f ", darkHours);
    snprintf(lightSys, sizeof(lightSys), "Light System: %.2f ", lightSystemHours);
    snprintf(lightArray, sizeof(lightArray), "Sun Light: %.2f ", lightHours);
    printString2Display(darkArray, strlen(darkArray), 9, 0);
    printString2Display(lightArray, strlen(lightArray), 10, 0);
    printString2Display(lightSys, strlen(lightSys), 11, 0);      
}

void GreenHouse(void)
{
   if (mode<4 || mode >9)
  {
    if(menuFlag == false)
    {
      menu();
      menuFlag = true;
    }
    keyPad =  ReadKeypad();
    if (keyPad != -1)
    {mode = keyPad;}
  }
  else if (mode == 4) {
    static bool redraw = true;
    DateTime t = date;
    if (redraw) {
        res();
        drawTimeSettingView();
        printCursor(cursorTime);
        redraw = false;
    }
    keyPad = ReadKeypad();
    if (keyPad != -1) {
      if (keyPad == 10)
      {
        cursorTime++;
      }
      else if (keyPad == 12)
      {
        cursorTime--;
      }
      else
      {
      config_time(cursorTime);
        cursorTime++;
      }
        if (cursorTime > 13) {
            cursorTime = 0;
            mode = 0;
            menuFlag = false;
            date = d;
            res();
            reset_lightSystem();
        }
        redraw = true;
    }
}
      else if (mode == 5)
    {
      int lastPrintedDay = -1;
      res();
        print_Records(index);
        lastPrintedDay = index;
      while (mode != 11)
      {
        updateScreen();
        keyPad = ReadKeypad();
        if(keyPad == 11 ) 
        {
          mode = keyPad;
          res();
        }
        else if(index != lastPrintedDay){
          res();
        print_Records(index);
        lastPrintedDay = index;
        }
      }
      menuFlag = false;
      mode = 0;
    }
  else if (mode == 6)
  {
    res();
    printString2Display("Setting Temperature Limits...", 29, 2, 1);
    printString2Display("First Max Then Min...", 20, 4, 1);
    while (mode != 11)
    {
      updateScreen();
      keyPad = ReadKeypad(); 
      if (keyPad == 11)
      {
        cursor = 0;
        mode = keyPad;
        res();
      }
      else if(keyPad != -1 && cursor < 4)
      {
       SetTempLimits( ++cursor,  keyPad);
       
      }
    }
          menuFlag = false;
  }
  else if(mode == 7)
  {
   fastMode();
   mode = 0;
  }else if(mode == 8)
  {
    res();
    ShowTempLimits(minTemp,maxTemp, 5, 2);
    while (mode != 11)
    {
      keyPad = ReadKeypad();
      if(keyPad == 11)
      {
        res();
        mode = keyPad;
      }
       updateScreen();
    }
          menuFlag = false;
  }
  else if(mode == 9)
  {
    res();
    print_timeStamp();
      while (mode != 11)
    {
      keyPad = ReadKeypad();
      if(keyPad == 11)
      {
        res();
        mode = keyPad;
      }
       updateScreen();  
  }
   menuFlag = false;
  }
  checkLightAndControlLED();
}

void timePassed(void)
{
  secondPassed();
  minutePassed();
  hourPassed();
  dayPassed();
}

void reset_lightSystem(void)
{
  lightMinutes = 0;
  darkMinutes = 0;
  lightSystemMinutes = 0;
  darkHours = 0;
  lightHours = 0;
  lightSystemHours = 0;
} 
