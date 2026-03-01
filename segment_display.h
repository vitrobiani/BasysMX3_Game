#include "def.h"
#ifndef SEGMENT
#define SEGMENT

const int segmentMap[10] = {
	0b00000010, // 0
	0b10011111, // 1
	0b00100100, // 2
	0b00001100, // 3
	0b10011001, // 4
	0b01001001, // 5
	0b01000001, // 6
	0b00011111, // 7
	0b00000000, // 8
	0b00001000  // 9
};

void displayNumber(int number) {
    if (number < 0 || number > 9999) {
        return; // Invalid number
    }
    int digits[4] = {0, 0, 0, 0}; // Array to hold individual digits
    for (int i = 3; i >= 0; i--) {
        digits[i] = number % 10;
        number /= 10;
    }
    for (int i = 3; i >= 0; i--) {
        displayDigit(digits[i], i, 0); // Display digits from left to right
    }
}

void displayDigit(int digit, int position, int decimalPoint) {
	if (digit < 0 || digit > 9 || position < 0 || position > 3) {
		return; // Invalid digit
	}
	int segmentValue = segmentMap[digit];
	LATGbits.LATG12 = (segmentValue >> 7) & 0x01;    // CA = A  
	LATAbits.LATA14 = (segmentValue >> 6) & 0x01;    // CB = B  
	LATDbits.LATD6  = (segmentValue >> 5) & 0x01;    // CC = C  
	LATGbits.LATG13 = (segmentValue >> 4) & 0x01;    // CD = D  
	LATGbits.LATG15 = (segmentValue >> 3) & 0x01;    // CE = E  
	LATDbits.LATD7  = (segmentValue >> 2) & 0x01;    // CF = F  
	LATDbits.LATD13 = (segmentValue >> 1) & 0x01;    // CG = G  
	LATGbits.LATG14 = (decimalPoint) ? 0 : 1;    // DP = .  

	LATBbits.LATB12 = 1;    // AN0
	LATBbits.LATB13 = 1;    // AN1
	LATAbits.LATA9  = 1;    // AN2
	LATAbits.LATA10 = 1;    // AN3

	switch (position)
	{
	case 0:
		LATAbits.LATA10 = 0;    // AN3
		break;
	case 1:
		LATAbits.LATA9  = 0;    // AN2
		break;
	case 2:
		LATBbits.LATB13 = 0;    // AN1
		break;
	case 3:
		LATBbits.LATB12 = 0;    // AN0
		break;
	default:
		break;
	}
	delay_ms(2);
}

void turn_off_segment_display() {
    LATBbits.LATB12 = 1;    // AN0
    LATBbits.LATB13 = 1;    // AN1
    LATAbits.LATA9  = 1;    // AN2
    LATAbits.LATA10 = 1;    // AN3
}

#endif