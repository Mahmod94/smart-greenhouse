#include "Disp.h"

unsigned char Read_Status_Display(void) {
    unsigned char Temp;

    //make databus as input
    (*AT91C_PIOC_ODR) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //enable pin 34-41 as input }

    //set dir
    (*AT91C_PIOC_OER) = (1 << 13); // enable output pin 50
    (*AT91C_PIOC_SODR) = (1 << 13); // Set dir

    (*AT91C_PIOC_PPUER) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //enable pullup for pin 34-41 }

    //clear oe (active low)
    (*AT91C_PIOC_OER) = (1 << 12);// enable output oe bus pin 51
    (*AT91C_PIOC_CODR) = (1 << 12); // clear oe bus pin 51

    //Set CD
    (*AT91C_PIOC_OER) = (1 << 14);// enable output CD bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 14); // set CD bus pin 49

    //Clear chip select display CE
    (*AT91C_PIOC_OER) = (1 << 15);// enable output CE bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 15); // clear CE bus pin 49

    //Clear read display RD
    (*AT91C_PIOC_OER) = (1 << 16);// enable output RD bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 16); // clear RD bus pin 49

    //Set write read WR
    (*AT91C_PIOC_OER) = (1 << 17);// enable output WR bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 17); // clear WR bus pin 49

    //Delay 
    Delay(20);

    //Read data bus and save it in temp 
    Temp = (((*AT91C_PIOC_PDSR) & 0x3FC)  >> 2);



    //Set chip select display 
    (*AT91C_PIOC_SODR) = (1 << 15); // Set CE bus pin 49
    //Set read display 
    (*AT91C_PIOC_SODR) = (1 << 16); // Set RD bus pin 49
    //Disable output (74chip)
    (*AT91C_PIOC_SODR) = (1 << 12); // Set oe bus pin 51
    //Set dir as output (74chip) 
    (*AT91C_PIOC_CODR) = (1 << 13); // Set dir
    return Temp;
}


void Write_Command_2_Display(unsigned char Command) {
    //Wait until Read_Status_Display returns an OK 

    unsigned char status = Read_Status_Display();
    //(AT91C_PIO_PDSR & 0x03) != 0x03
    while ((status & 0x03) != 0x03)
    {
        status = Read_Status_Display();
    }
    //Set databus as output 
     (*AT91C_PIOC_OER) =(1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //enable pin 34-41 as input }
    //disable pullup for pin 34-41 
     (*AT91C_PIOC_PPUDR) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9);

    //Clear databus
     (*AT91C_PIOC_CODR) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //Clear pin 34-41 as input }


//Set Command to databus 
     (*AT91C_PIOC_SODR) = ((Command & 0xFF) << 2);
     
    //Set dir as output (74chip) 
    (*AT91C_PIOC_OER) = (1 << 13); // enable output pin 50
    (*AT91C_PIOC_CODR) = (1 << 13); // Clear dir
  //Enable output (74chip) 
    (*AT91C_PIOC_OER) = (1 << 12);// enable output oe bus pin 51
    (*AT91C_PIOC_CODR) = (1 << 12); // clear oe bus pin 51
  //Set C/D signal High (1 = Command) 
    (*AT91C_PIOC_OER) = (1 << 14);// enable output CD bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 14); // Set CD bus pin 49
  //Clear chip select display 
    (*AT91C_PIOC_OER) = (1 << 15);// enable output CE bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 15); // clear CE bus pin 49
  //Clear write display 
    (*AT91C_PIOC_OER) = (1 << 17);// enable output WR bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 17); // clear WR bus pin 49
  //Make a Delay 
    Delay(20);
    //Set chip enable display 
    (*AT91C_PIOC_OER) = (1 << 15);// enable output CE bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 15); // clear CE bus pin 49
  //Set write display 
    (*AT91C_PIOC_OER) = (1 << 17);// enable output WR bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 17); // clear WR bus pin 49
  //Disable output (74chip) 
    (*AT91C_PIOC_OER) = (1 << 12);// enable output oe bus pin 51
    (*AT91C_PIOC_SODR) = (1 << 12); // clear oe bus pin 51
  //Make databus as input

   (*AT91C_PIOC_ODR) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //enable pin 34-41 as input }
    
}

void Write_Data_2_Display(unsigned char Data) {
    //Delay(10000);
    unsigned char status = Read_Status_Display();
    while ((status & 0x03) != 0x03)
    {
        status = Read_Status_Display();
    }
    (*AT91C_PIOC_OER) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //enable pin 34-41 as output }



     (*AT91C_PIOC_PPUDR) =(1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //disable pullup for pin 34-41 }
    //Clear databus
    (*AT91C_PIOC_CODR) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //Clear pin 34-41 }

      (*AT91C_PIOC_SODR) = ((Data & 0xFF) << 2);

    //set dir as output
    (*AT91C_PIOC_OER) = (1 << 13); // enable output pin 50
    (*AT91C_PIOC_CODR) = (1 << 13); // Clear dir

    // enable output oe
    (*AT91C_PIOC_OER) = (1 << 12);// enable output oe bus pin 51
    (*AT91C_PIOC_CODR) = (1 << 12); // clear oe bus pin 51

    //Clear C/D signal High (0 = Data)
    (*AT91C_PIOC_OER) = (1 << 14);// enable output CD bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 14); // clear CD bus pin 49

    //Clear chip select display
    (*AT91C_PIOC_OER) = (1 << 15);// enable output CE bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 15); // clear CE bus pin 49

    //Clear write display
    (*AT91C_PIOC_OER) = (1 << 17);// enable output WR bus pin 49
    (*AT91C_PIOC_CODR) = (1 << 17); // clear WR bus pin 49

    Delay(20);

    //Set chip enable display
    (*AT91C_PIOC_OER) = (1 << 15);// enable output CE bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 15); // clear CE bus pin 49

    //Set write display
    (*AT91C_PIOC_OER) = (1 << 17);// enable output WR bus pin 49
    (*AT91C_PIOC_SODR) = (1 << 17); // set WR bus pin 49

    //Disable output (74chip)
    (*AT91C_PIOC_OER) = (1 << 12);// enable output oe bus pin 51
    (*AT91C_PIOC_SODR) = (1 << 12); // set oe bus pin 51

    //Make databus as input
     (*AT91C_PIOC_ODR) = (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9); //enable pin 34-41 as input

}



void Init_Display(void) {
  
    //Clear Reset display
    //(*AT91C_PIOD_OER) = (1 << 0); // output enable pin 25
    (*AT91C_PIOD_CODR) = (1 << 0); // clear pin 25 reset display
 //Make a Delay
    Delay(20);
    //Set Reset display
    (*AT91C_PIOD_SODR) = (1 << 0); // set pin 25 enable reset display
    Write_Data_2_Display(0x00);
    Write_Data_2_Display(0x00);
    Write_Command_2_Display(0x40);//Set text home address
    Write_Data_2_Display(0x00);
    Write_Data_2_Display(0x40);
    Write_Command_2_Display(0x42); //Set graphic home address
    Write_Data_2_Display(0x1e);
    Write_Data_2_Display(0x00);
    Write_Command_2_Display(0x41); // Set text area
    Write_Data_2_Display(0x1e);
    Write_Data_2_Display(0x00);
    Write_Command_2_Display(0x43); // Set graphic area
    Write_Command_2_Display(0x80); // text mode
    Write_Command_2_Display(0x94); // Text on graphic off
    res(); //Blank the screen from all the craps
    
}


void res(void) {

    Write_Data_2_Display(0x00);
    Write_Data_2_Display(0x00);
    Write_Command_2_Display(0x24);

    for (int pixel = 0; pixel < (500); pixel++)
    {
        Write_Data_2_Display(0x00);
        Write_Command_2_Display(0xc0);
    }
}

void setPosition(unsigned int posX, unsigned int posY)
{

  unsigned int p = 30*posX+posY; // calculate the address

  unsigned char lowPart = (p & 255); // get the low part

  unsigned char highPart = (p >> 8); // get the high part

  Write_Data_2_Display(lowPart); // send the low part
  
  Write_Data_2_Display(highPart); // send the high part

  // Set Address pointer
  
  Write_Command_2_Display(0x24); // send the command

}


void convertAsci(unsigned char c)
{
  
  if(c>='a'&&c<='z'){
  c = c - 'a' + 65;
  }else if(c>='A'&&c<='Z'){
    c = c - 'A' + 0x21;
  }
else if(c>='0'&&c<='9'){
    c = c - '0' + 16;
  }else if(c == '.'){
    c = 14;
  }else if(c == ':'){
    c = 0x1A;
  }else if
  (c == ' '){
    c = 0;
  }else if(c == '/'){
   c = 0x0F;
  }else if(c == '_'){
    c = 0x3F;
  }else if(c == '-'){c = 0x0D;}

  Write_Data_2_Display(c);
	// Data Write and Non-Variable ADP

  Write_Command_2_Display(0xC0);
}

