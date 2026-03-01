#ifndef DEF
#define DEF

#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include <sys/attribs.h>
//#include <string.h>
 #include <p32xxxx.h>

#pragma config JTAGEN = OFF     
#pragma config FWDTEN = OFF
#pragma config FNOSC =	FRCPLL
#pragma config FSOSCEN =	OFF
#pragma config POSCMOD =	EC
#pragma config OSCIOFNC =	ON
#pragma config FPBDIV =     DIV_1
#pragma config FPLLIDIV =	DIV_2
#pragma config FPLLMUL =	MUL_20
#pragma config FPLLODIV =	DIV_1

#define SIZE 22
#define NUM_TYPES 22

#define EMPTY  0
#define TREE 1
#define HERO 2
#define ENEMY  3
#define HOUSE  4
#define WATER  5
#define CASTLE 6
#define CHILD  7
#define CAVE 8
#define OLDMAN 9
#define HORIZONTAL_PLANK 10
#define VERTICAL_PLANK 11
#define UPPER_LEFT 12
#define UPPER_RIGHT 13
#define LOWER_LEFT 14
#define LOWER_RIGHT 15
#define CAVE_WALL 16
#define LEFT_ARC 17
#define RIGHT_ARC 18
#define SHOVEL 19
#define KEY 20
#define EXIT 21

int _rand1 = 0;
int _rand3 = 0;

int random_int(int lower, int upper) {
    _rand1 = (_rand1 * 123);
    _rand3 = (_rand3 * 987);
    return (_rand1 + _rand3) % (upper - lower) + lower;
}

typedef enum {
    eCRight = 0x14, eCLeft = 0x10, eCUp = 0x80, eCDown = 0xc0, eCCenter, eDRight = 0x1c, eDLeft = 0x18
} eShiftDirections;

typedef enum {
	None = -1, Count = 1, Shift = 2, Swing = 3
} eState;

int cursorX = 0;
int cursorY = eCUp;

int state = -1;
int firstEnterState = 0;
int dir = 0;
int fast = 0;
int AorB = 0;

int billboardIndexer = 0;
int billboardDirection = 1;
int topModeIndexer = 16;

char billStr[20] = "None";
int billStrLen = 4;
char* modeStr = "";
int modeStrLen = 0;

char pressed_key_str[2];
int pressed_key_int;

char counter0 = '0';
char counter1 = '0';

// Define your system constants (adjust to your microcontroller's clock)
#define FCY8        8000000UL  // Example: 8 MHz instruction cycle frequency
#define FCY12        12000000UL  // Example: 12 MHz instruction cycle frequency
#define PRESCALER  2          // Using prescaler 1:2 (T2CONbits.TCKPS = 1)
//                           C        X      E        X      G       A       B      C
const double noteFreq[] = {261.63, 293.66, 329.63, 349.23, 392.00, 440.00, 493.88, 523.25};
#define NUM_NOTES (sizeof(noteFreq)/sizeof(noteFreq[0]))


void configurations() {
	pressed_key_int = -1;
	pressed_key_str[0] = 'X';

	TRISA&=0xff00;//led
    TRISFbits.TRISF3 = 1; // RF3 (SW0) configured as input
    TRISFbits.TRISF5 = 1; // RF5 (SW1) configured as input
    TRISFbits.TRISF4 = 1; // RF4 (SW2) configured as input
    TRISDbits.TRISD15 = 1; // RD15 (SW3) configured as input
    TRISDbits.TRISD14 = 1; // RD14 (SW4) configured as input
    TRISBbits.TRISB11 = 1; // RB11 (SW5) configured as input
    ANSELBbits.ANSB11 = 0; // RB11 (SW5) disabled analog
    TRISBbits.TRISB10 = 1; // RB10 (SW6) configured as input
    ANSELBbits.ANSB10 = 0; // RB10 (SW6) disabled analog
    TRISBbits.TRISB9 = 1; // RB9 (SW7) configured as input
    ANSELBbits.ANSB9 = 0; // RB9 (SW7) disabled analog
    TRISBbits.TRISB14 = 0; // RB14 (Speaker) configured as out
    ANSELBbits.ANSB14 = 0; // RB14 (Speaker) disabled analog

    // configuring the lcd display
    TRISBbits.TRISB15 = 0; // RB15 (DISP_RS) set as an output
    ANSELBbits.ANSB15 = 0; // disable analog functionality on RB15 (DISP_RS)
    TRISDbits.TRISD5 = 0; // RD5 (DISP_RW) set as an output
    TRISDbits.TRISD4 = 0; // RD4 (DISP_EN) set as an output
    TRISBbits.TRISB0 = 0; 
    // TRISEbits.TRISE0 = 1; // RE0 (DB0) set as input (change 1 to 0 for
    TRISE &= 0xff00;
    ANSELEbits.ANSE2 = 0;
    ANSELEbits.ANSE4 = 0;
    ANSELEbits.ANSE5 = 0;
    ANSELEbits.ANSE6 = 0;
    ANSELEbits.ANSE7 = 0;

	// OUTPORT X
	TRISCbits.TRISC2=0;//RC2
	TRISCbits.TRISC1=0;//RC1
	TRISCbits.TRISC4=0;//RC4            
	TRISGbits.TRISG6=0;//RG6
	ANSELGbits.ANSG6=0;//???????

	// INPORT Y
	TRISCbits.TRISC3 =1;//RC3
	CNPUCbits.CNPUC3;
	TRISGbits.TRISG7=1;//RG7
	ANSELGbits.ANSG7=0;
	CNPUGbits.CNPUG7;                  
	TRISGbits.TRISG8=1;//RG8
	ANSELGbits.ANSG8=0;//???????
	CNPUGbits.CNPUG8;//???
	TRISGbits.TRISG9=1;//RG9
	ANSELGbits.ANSG9=0;// deactivate analog
	CNPUGbits.CNPUG9;//????? 

    // Enabling RGB light
	TRISDbits.TRISD2 = 0; // Enable RED as input
	ANSELDbits.ANSD2 = 0;
	TRISDbits.TRISD12 = 0; // Enable GREEN as input 
	TRISDbits.TRISD3 = 0; // Enable BLUE as input
	ANSELDbits.ANSD3 = 0;

    // Enabling the buttons
    TRISBbits.TRISB1 = 1; // RB1 (BTNU) configured as input 
    ANSELBbits.ANSB1 = 0; // RB1 (BTNU) disabled analog 
    TRISBbits.TRISB0 = 1; // RB1 (BTNL) configured as input 
    ANSELBbits.ANSB0 = 0; // RB1 (BTNL) disabled analog 
    TRISFbits.TRISF4 = 1; // RF0 (BTNC) configured as input  
    TRISBbits.TRISB8 = 1; // RB8 (BTNR) configured as input 
    ANSELBbits.ANSB8 = 0; // RB8 (BTNR) disabled analog 
    TRISAbits.TRISA15 = 1; // RA15 (BTND) configured as input

    // Enabling the 7-segment display
	TRISBbits.TRISB12 = 0; //RB12 set as output AN0
	ANSELBbits.ANSB12 = 0; //RB12 analog functionality disabled 
	TRISBbits.TRISB13 = 0; //RB13 set as output AN1
	ANSELBbits.ANSB13 = 0; //RB13 analog functionality disabled 
	TRISAbits.TRISA9 = 0; //RA9 set as output AN2
	TRISAbits.TRISA10 = 0; //RA10 set as output AN3
	TRISGbits.TRISG12 = 0; //RG12 set as output CA
	TRISAbits.TRISA14 = 0; //RA14 set as output CB
	TRISDbits.TRISD6 = 0; //RD6 set as output CC
	TRISGbits.TRISG13 = 0; //RG13 set as output CD
	TRISGbits.TRISG15 = 0; //RG15 set as output CE
	TRISDbits.TRISD7 = 0; //RD7 set as output CF
	TRISDbits.TRISD13 = 0; //RD13 set as output CG
	TRISGbits.TRISG14 = 0; //RG14 set as output DP

    // Enabling the analog inputs
    TRISBbits.TRISB2 = 1;
    ANSELBbits.ANSB2 = 1;
    TRISBbits.TRISB4 = 1;
    ANSELBbits.ANSB4 = 1;

	
	PORTA = 0;
}

void delay_ms(unsigned int milliseconds) {
    unsigned int i, j;
    for (i = 0; i < milliseconds; i++) {
        for (j = 0; j < 4000; j++) {
            // This loop creates a delay of approximately 1 millisecond
            // Adjust the inner loop count based on your clock speed
            __asm__("nop"); // No operation (to prevent optimization)
        }
    }
}


#endif