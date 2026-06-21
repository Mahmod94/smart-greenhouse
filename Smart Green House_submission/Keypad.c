#include "Keypad.h"



int colarray[] = {7,9,8};
int rowarray[] = {5,2,3,4};


int ReadKeypad(void) {
    int value = -1;
    (*AT91C_PIOC_PPUER) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5); 

    (*AT91C_PIOC_PPUDR) =  (1 << 7) | (1 << 8) | (1 << 9);
    (*AT91C_PIOC_ODR) = (1 << 2); // enable input for row4
    (*AT91C_PIOC_ODR) = (1 << 3); // enable input for row3
    (*AT91C_PIOC_ODR) = (1 << 4); // enable input for row2
    (*AT91C_PIOC_ODR) = (1 << 5); // enable input for row1

    (*AT91C_PIOD_CODR) = (1 << 2);// enable output oe bus

    (*AT91C_PIOC_OER) = (1 << 7);
    (*AT91C_PIOC_SODR) = (1 << 7);

    (*AT91C_PIOC_OER) = (1 << 8);
    (*AT91C_PIOC_SODR) = (1 << 8);

    (*AT91C_PIOC_OER) = (1 << 9);
    (*AT91C_PIOC_SODR) = (1 << 9);


  
    int col = 0;
    int row = 0;
    for (col = 0; col < 3; col++) {
        (*AT91C_PIOC_CODR) = (1 << colarray[col]);
        for (row = 0; row < 4; row++) {
          Delay(100);
            if (((*AT91C_PIOC_PDSR) & (1 << rowarray[row])) == 0) {
                value = row * 3 + col + 1;
                
            }
        }
        (*AT91C_PIOC_SODR) = (1 << colarray[col]);
    }

    (*AT91C_PIOC_ODR) = (1 << 7); //enable pin 39 as input col 3
    (*AT91C_PIOC_ODR) = (1 << 8); //enable pin 40 as input col 1
    (*AT91C_PIOC_ODR) = (1 << 9); //enable pin 41 as input col 2

    (*AT91C_PIOD_SODR) = (1 << 2); // clear oe bus

    if (value != -1)
      Delay(3000000);
    return value;
}