#include "Temp.h"

bool globalFlag = 0;

void Init_Temp(void) {
  (*AT91C_TC0_CMR) = (*AT91C_TC0_CMR) & (0xFFFFFFF8); // select timer_clock1
  (*AT91C_TC0_CCR) = (1<<0) | (1<<2); //Counter reset and enable clock
  (*AT91C_TC0_CMR) = (*AT91C_TC0_CMR) & (0xFFF0FFFF) | (0x00060000);
  (*AT91C_PIOB_OER) = (1<<25); // enable output for pb 25 
  (*AT91C_PIOB_PPUDR)= (1<<25);// disable pullup resistance for pin 25

  (*AT91C_PIOB_SODR) = (1 << 25); // Start the signal high
    //Crate Reset puls
    (*AT91C_PIOB_SODR) = (1 << 25); // Start the signal high
    (*AT91C_PIOB_CODR) = (1 << 25); // Put the signal low
    Waitms(16);                    // Wait for the sensor to reset
    (*AT91C_PIOB_SODR) = (1 << 25); // Drive the signal high and keep it high
    
    //Configure the NVIC for the timer interrupts, adjust the IRQ as necessary
    NVIC_ClearPendingIRQ(TC0_IRQn);  // Clear any pending interrupts (ensure this is the correct IRQ)
    NVIC_SetPriority(TC0_IRQn, 5);   // Set priority for the IRQ
    NVIC_EnableIRQ(TC0_IRQn);        // Enable the IRQ
   uint32_t status = (*AT91C_TC0_SR);    // Clear old interrupts by reading the status register
}

void Measure_Temp(void) {
// Create an initial pulse to reset the temperature sensor
      (*AT91C_TC0_CCR) = (1 << 2);    // Software reset to the timer counter after setting up measurement
    (*AT91C_PIOB_OER) = (1 << 25);
    (*AT91C_PIOB_SODR) = (1 << 25); // Start the signal high

    (*AT91C_PIOB_CODR) = (1 << 25); // Put the signal low
    Waitms(16);                    // use systick
    (*AT91C_PIOB_SODR) = (1 << 25); // Drive the signal high and keep it high
    (*AT91C_PIOB_CODR) = (1 << 25); // Put the signal low

    (*AT91C_PIOB_SODR) = (1 << 25);

    (*AT91C_PIOB_ODR) = (1 << 25);

   (*AT91C_TC0_IER) = (1 << 6); // Enable interrupt for the Load Register B Status
}


void TC0_Handler(void){
  (*AT91C_TC0_IDR) = (1 << 6);  // Disable the interrupt and wait until calculating the temperature
  uint32_t status = (*AT91C_TC0_SR);
  globalFlag = 1;
}