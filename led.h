#include "def.h"
#include "screen.h"
#ifndef LED
#define LED

void binary_counter() { 
    setBillString("Count ", 6);
    stringConcat(billStr, (dir) ? "Down" : "Up");
    stringConcat(billStr, (fast) ? " Fast" : " Slow");
    billStrLen = (dir) ? 15 : 13;
    modeStr = "Mode 1:";
    modeStrLen = 7;

	if (!firstEnterState) {
		firstEnterState = 1;
		PORTA = 0;
		return;
	}
	

    if (dir) {
        PORTA--; 
        if (PORTA < 0) {
			firstEnterState = 0;
            return;
        }
    }
    else {
        PORTA++;
    }
}

void shifting_light() {
    setBillString("Shift ", 6);
    stringConcat(billStr, (dir) ? "Right" : "Left" );
    stringConcat(billStr, (fast) ? " Fast" : " Slow");
    billStrLen = (dir) ? 16 : 15;
    modeStr = "Mode 2:";
    modeStrLen = 7;

	if (!firstEnterState) {
		firstEnterState = 1;
		if (dir) {
			PORTA = 128;
		} else {
			PORTA = 1;
		}
		return;
	}
	
    if (dir) {
        if (PORTAbits.RA0 == 1) {
			firstEnterState = 0;
            return;
        }
        PORTA = PORTA >> 1;
    }
    else {
        if (PORTAbits.RA7 == 1) {
			firstEnterState = 0;
            return;
        }
        PORTA = PORTA << 1; 
    }
}

void fan() {
    setBillString("Swing ", 6);
    stringConcat(billStr, (dir) ? "Close" : "Open");
    billStrLen = (dir) ? 11 : 10;
    stringConcat(billStr, (fast) ? " Fast" : " Slow");
    billStrLen = (dir) ? 16 : 15;
    modeStr = "Mode 2:";
    modeStrLen = 7;

	if (!firstEnterState) {
		firstEnterState = 1;
		if (dir) {
			PORTA = 0x81;
		} else {
			PORTA = 0x18;
		}
		return;
	}
	

    int x = (dir) ? (PORTA & 0x000f) << 1 : (PORTA & 0x000f) >> 1; // just LSB shifted right or left (depends on dir)
    int y = (dir) ? (PORTA & 0x00f0) >> 1 : (PORTA & 0x00f0) << 1; // just MSB shifted left or left (depends on dir)
    PORTA = x | y; // setting PORTA 

    if ((dir == 0 && PORTAbits.RA0 == 1) || (dir == 1 && PORTAbits.RA3 == 1)) {
		firstEnterState = 0;
    }
}

void RGB_turn_off() {
	PORTDbits.RD2 = 0; // red
	PORTDbits.RD12 = 0; // green 
	PORTDbits.RD3 = 0; // blue
}

void RGB_turn_red() {
	PORTDbits.RD2 = 1; // red
	PORTDbits.RD12 = 0; // green 
	PORTDbits.RD3 = 0; // blue
}

void RGB_turn_green() {
	PORTDbits.RD2 = 0; // red
	PORTDbits.RD12 = 1; // green 
	PORTDbits.RD3 = 0; // blue
}

void RGB_turn_blue () {
	PORTDbits.RD2 = 0; // red
	PORTDbits.RD12 = 0; // green 
	PORTDbits.RD3 = 1; // blue
}

void RGB_turn_purple () {
	PORTDbits.RD2 = 1; // red
	PORTDbits.RD12 = 0; // green 
	PORTDbits.RD3 = 1; // blue
}


#endif