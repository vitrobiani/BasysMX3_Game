#include "def.h"
#include "screen.h"
#ifndef KEYPAD
#define KEYPAD

int checkKeypad() {
	if(checkDCBA() != -1) return checkDCBA();
	if(checkE963() != -1) return checkE963();
	if(checkF852() != -1) return checkF852();
	if(check0741() != -1) return check0741();
	return -1;
}

int checkDCBA() {
	prepCheckDCBA();
	if (!PORTCbits.RC3) { // checking D
		return 0xD;
	} else if (!PORTGbits.RG7) { // checking C
		return 0xC;
	} else if (!PORTGbits.RG8) { // checking B
		return 0xB;
	} else if (!PORTGbits.RG9) { // checking A
		return 0xA;
	}
	return -1;
}

int checkE963() {
	prepCheckE963();
	if (!PORTCbits.RC3) { // checking E
		return 0xE;
	} else if (!PORTGbits.RG7) { // checking 9
		return 9;
	} else if (!PORTGbits.RG8) { // checking 6
		return 6;
	} else if (!PORTGbits.RG9) { // checking 3
		return 3;
	}
	return -1;
}

int checkF852() {
	prepCheckF852();
	if (!PORTCbits.RC3) { // checking F
		return 0xF;
	} else if (!PORTGbits.RG7) { // checking 8
		return 8;
	} else if (!PORTGbits.RG8) { // checking 5
		return 5;
	} else if (!PORTGbits.RG9) { // checking 2
		return 2;
	}
	return -1;
}

int check0741() {
	prepCheck0741();
	if (!PORTCbits.RC3) { // checking 0
		return 0;
	} else if (!PORTGbits.RG7) { // checking 7
		return 7;
	} else if (!PORTGbits.RG8) { // checking 4
		return 4;
	} else if (!PORTGbits.RG9) { // checking 1
		return 1;
	}
	return -1;
}

void prepCheckDCBA() {
	PORTCbits.RC2=0;
	PORTCbits.RC1=1;
	PORTCbits.RC4=1;
	PORTGbits.RG6=1;
}

void prepCheckE963() {
	PORTCbits.RC2=1;
	PORTCbits.RC1=0;
	PORTCbits.RC4=1;
	PORTGbits.RG6=1;
}

void prepCheckF852() {
	PORTCbits.RC2=1;
	PORTCbits.RC1=1;
	PORTCbits.RC4=0;
	PORTGbits.RG6=1;
}

void prepCheck0741() {
	PORTCbits.RC2=1;
	PORTCbits.RC1=1;
	PORTCbits.RC4=1;
	PORTGbits.RG6=0;
}

void printKeypadFunction() {
	keypad_to_string();
	if (pressed_key_str[0]) {
		writeStringOnCursor(pressed_key_str, 1);
		pressed_key_str[0] = 0;
		for(int j=0;j<256000;j++);
	}
}

void playNoteHigh(int note, int low) {
    // Map Output Compare 1 (OC1) to RB14 (your speaker/horn pin)
    RPB14R = 0x0C; // Map OC1 to RB14

    // Configure Timer2 (common settings before playing any note)
    T2CON = 0;               // Stop Timer2 and clear settings
    T2CONbits.TCKPS = 1;     // Prescaler 1:2
    TMR2 = 0;                // Clear Timer2

    // Configure Output Compare 1 (common settings)
    OC1CON = 0;            // Reset OC1 configuration

    // Loop through each note in the scale
	// Calculate new PR2 value for desired note frequency:
	// PR2 = (FCY / (PRESCALER * desired_frequency)) - 1
	uint32_t newPR2 = (uint32_t)((FCY8 / (PRESCALER * note)) - 1);

	// Update Timer2 period to adjust the PWM frequency
	PR2 = newPR2;

	// Configure OC1 for a 50% duty cycle (half of PR2)
	OC1R  = newPR2 / 2;
	OC1RS = newPR2 / 2;

	// Set Output Compare module to PWM mode without fault pin
	OC1CONbits.OCM = 0b110;

	// Turn on Timer2 and OC1 for this note
	T2CONbits.ON = 1;
	OC1CONbits.ON = 1;

	for(int j=0;j<128000;j++);

        // Turn off OC1 and Timer2 before moving to the next note
	OC1CONbits.ON = 0;
	T2CONbits.ON = 0;
}

void playNote(int note, int low) {
    // Map Output Compare 1 (OC1) to RB14 (your speaker/horn pin)
    RPB14R = 0x0C; // Map OC1 to RB14

    // Configure Timer2 (common settings before playing any note)
    T2CON = 0;               // Stop Timer2 and clear settings
    T2CONbits.TCKPS = 1;     // Prescaler 1:2
    TMR2 = 0;                // Clear Timer2

    // Configure Output Compare 1 (common settings)
    OC1CON = 0;            // Reset OC1 configuration

    // Loop through each note in the scale
	// Calculate new PR2 value for desired note frequency:
	// PR2 = (FCY / (PRESCALER * desired_frequency)) - 1
	uint32_t newPR2 = (uint32_t)((FCY12 / (PRESCALER * note)) - 1);

	// Update Timer2 period to adjust the PWM frequency
	PR2 = newPR2;

	// Configure OC1 for a 50% duty cycle (half of PR2)
	OC1R  = newPR2 / 2;
	OC1RS = newPR2 / 2;

	// Set Output Compare module to PWM mode without fault pin
	OC1CONbits.OCM = 0b110;

	// Turn on Timer2 and OC1 for this note
	T2CONbits.ON = 1;
	OC1CONbits.ON = 1;

	for(int j=0;j<128000;j++);

        // Turn off OC1 and Timer2 before moving to the next note
	OC1CONbits.ON = 0;
	T2CONbits.ON = 0;
}

void keypad_to_string() {
 	switch(checkKeypad()) {
 		case 0:
 			pressed_key_str[0] = '0';
			playNoteHigh(noteFreq[0], 0);
 			break;
 		case 1:
 			pressed_key_str[0] = '1';
			playNoteHigh(noteFreq[3], 0);
 			break;
 		case 2:
 			pressed_key_str[0] = '2';
			playNoteHigh(noteFreq[7], 0);
 			break;
 		case 3:
 			pressed_key_str[0] = '3';
			playNote(noteFreq[3], 1);
 			break;
 		case 4:
 			pressed_key_str[0] = '4';
			playNoteHigh(noteFreq[2], 0);
 			break;
 		case 5:
 			pressed_key_str[0] = '5';
			playNoteHigh(noteFreq[6], 0);
 			break;
 		case 6:
 			pressed_key_str[0] = '6';
			playNote(noteFreq[2], 1);
 			break;
 		case 7:
 			pressed_key_str[0] = '7';
			playNoteHigh(noteFreq[1], 0);
 			break;
 		case 8:
 			pressed_key_str[0] = '8';
			playNoteHigh(noteFreq[5], 0);
 			break;
 		case 9:
 			pressed_key_str[0] = '9';
			playNote(noteFreq[1], 1);
 			break;
 		case 0xA:
 			pressed_key_str[0] = 'A';
			playNote(noteFreq[7], 1);
 			break;
 		case 0xB:
 			pressed_key_str[0] = 'B';
			playNote(noteFreq[6], 1);
 			break;
 		case 0xC:
 			pressed_key_str[0] = 'C';
			playNote(noteFreq[5], 1);
 			break;
 		case 0xD:
 			pressed_key_str[0] = 'D';
			playNote(noteFreq[4], 1);
 			break;
 		case 0xE:
 			pressed_key_str[0] = 'E';
			playNote(noteFreq[0], 1);
 			break;
 		case 0xF:
 			pressed_key_str[0] = 'F';
			playNoteHigh(noteFreq[4], 0);
 			break;
		default:
			return;
 	}
	pressed_key_str[1] = '\0';
 }

#endif