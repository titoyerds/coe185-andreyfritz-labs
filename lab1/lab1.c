/********************************************
*
*  Name: Andrey Fritz L. Solijon
*  Email: andreyfritz.solijon@g.msuiit.edu.ph
*  Lab section: H78
*  Assignment: Lab 1 - Arduino Input and Output
*  Description: This program shows how to produce different morse code signals of characters using bit fiddling and delays.
*
********************************************/

#include <avr/io.h>
#include <util/delay.h>

#define DOT_LENGTH  200         /* Define the length of a "dot" time in msec */
#define DASH_LENGTH  600         /* Define the length of a "dash" time in msec */

void dot(void);
void dash(void);
void makeOutput(char);
char checkInput(char);

int main(void)
{

  // Initialize appropriate DDR registers
  DDRB = 0x00;          // Configure Port B as input for the buttons.
  DDRD |= (1 << PD2);   // Configure Port D, bit 2 as an output for the LED.
  
  // Initialize the LED output to 0
	PORTD &= ~(1 << PD2);   // Set the output port of the LED to 0 or LOW to prevent random values.
  
  // Enable the pull-up resistors for the 
  // 3 button inputs 
	PORTB |= (1 << PB3) | (1 << PB4) | (1 << PB5);   // Enable pull-up resistors for button inputs PB3 - PB5 to prevent floating voltages.

  // Loop forever
  while (1) {
	//  Use "if" statements and the checkInput()
	//  function to determine if a button
	//  is being pressed and then output
	//  the correct dot/dash sequence by
	//  calling the dot() and dash(), and 
	//  using appropriate delay functions

    if (checkInput(3) != 0) {  // Is button 1 pressed? If yes, execute morse code for 'M' in which button 1 is equivalent to PB3.
    //=======CHECKPOINT========
    //   makeOutput(1);        // If so, turn LED on
    // } else {
    //   makeOutput(0);
    //=========================
      dash();
      dash();
      _delay_ms(100);          // added inter-character delay to easily determine the morse code signals of each characters.
    }

    if (checkInput(4) != 0) {   // Execute morse code of 'S' if button 2 is pressed equivalent to PB4.
      dot();
      dot();
      dot();
      _delay_ms(100);
    }

    if (checkInput(5) != 0) {   // Execute morse code of 'U' if button 3 is pressed equivalent to PB5.
      dot();
      dot();
      dash();
      _delay_ms(100);
    }
  }
  return 0;   /* never reached */
}

/*
  dot() - Makes the output LED blink a "dot".

  Write code to generate a dot by using the makeOutput function
  to turn the output ON and OFF with appropriate delays.
  Be sure you don't forget to also delay an
  appropriate time after you turn the output off.
*/
void dot()    // LED turns on and off with a delay of 1 time unit between them.
{
  makeOutput(1);
  _delay_ms(DOT_LENGTH);
  makeOutput(0);
  _delay_ms(DOT_LENGTH);
}

/*
  dash() - Makes the output LED blink a "dash".

  Write code to generate a dash by using the makeOutput function
  to turn the output ON and OFF with appropriate delays.
  Be sure you don't forget to also delay an
  appropriate time after you turn the output off.
*/
void dash()   // LED turns on and off with a longer delay of 3 time units between to represent a dash.
{
  makeOutput(1);
  _delay_ms(DASH_LENGTH);
  makeOutput(0);
  _delay_ms(DASH_LENGTH);
}

/*
  makeOutput() - Changes the output bit (Group D, bit 2) to either
  a zero or one, based on the input argument "value".
  
  If the argument is zero, turn the output OFF,
  otherwise turn the output ON. 
  
  Do not use any delays here.  Just use bit-wise operations
  to make the appropriate PORT bit turn on or off.
*/
void makeOutput(char value)    
{
  if (value == 1) {           // When the value is 1, PD2 will be set to HIGH which will turn on the LED.
    PORTD |= (1 << PD2);
  }
  else {                      // Otherwise it will be set back to LOW which will turn off the LED.
    PORTD &= ~(1 << PD2);
  }
}

/*
  checkInput(bit) - Checks the state of the input bit in Group B specified by
  the "bit" argument (0-7), and returns 1 if the button is pressed, or 0 if
  the button is not pressed.
  
  Write code to use the appropriate group's PIN register and determine if  
  the specified bit (which is passed as the argument) of that group is
  pressed or not.  Think carefully about what bit value means "pressed"
  when connected to a pushbutton.
 */
char checkInput(char bit)
{
  if (PINB & (1 << bit)) {    // When the button is not pressed, the value of its pin would be 1 due to the pull-up resistors.
    return 0;                 // When compared with a masked bit, it will return a non-zero value or interpreted as TRUE which means the button is not pressed and the function returns 0 relating to that.
  } 
  else {                      // Otherwise when the button is pressed, the value will be changed to 0 or LOW and when comapred with a
    return 1;                 // masked bit, it will return a zero or FALSE value meaning there is a change in the selected bit from not pressed to pressed and the function returns a value of 1 to indicate the button is pressed.
  }
}
