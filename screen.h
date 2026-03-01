#include "def.h"
#ifndef SCREEN
#define SCREEN

void goToCGRAM() {
	prepSendControl();
	PORTE=0x40;//CGRAM
	pulseDown();
	busy();
}

void returnToDDRAM() {
	prepSendControl();
	PORTE=0x80;//DDRAM
	pulseDown();
	busy();
}

void addCharsToCGRAM(int amount, char ch[amount*8]) {
	goToCGRAM(); 

    for(int i = 0; i < amount*8; i++) {
        writeAndUpdate(ch[i]);
    }
	returnToDDRAM();
}

void addCharToCGRAM(int cgramIndex, char ch[8]) {
    int cgramAddress = 0x40 + (cgramIndex * 8);

    // Set the CGRAM address
    prepSendControl();
    PORTE = cgramAddress;
    pulseDown();
    busy();

    for (int i = 0; i < 8; i++) {
        writeAndUpdate(ch[i]);
    }
	returnToDDRAM();
}
// 0x15,0x15,0x1f,0x1f,0x15,0x1b,0x15,0x1f, // the castle
// 0x6,0x6,0x2,0x7,0x1b,0x1f,0x17,0x15,     // the old man
// 0x1f,0x15,0x1b,0x1f,0xe,0x15,0xe,0xa,    // the bad guys
// 0x0,0x0,0xe,0x1b,0x15,0xe,0x4,0xa,       // the children
// 0x4,0xe,0x1f,0x11,0x17,0x17,0x1f,0x6,    // the house
// 0x4,0xe,0x15,0xe,0x15,0xe,0x15,0x4,      // the tree
// 0x0,0xe,0x11,0x11,0x11,0x11,0x11,0x1f,   // the cave
// 0xa,0x15,0x0,0xa,0x15,0x0,0xa,0x15,   // the water
void addTextureToCGRAM(int cgramIndex, int type) {
    switch (type) {
    case EMPTY: {
        char texture0[8] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}; // empty
        addCharToCGRAM(cgramIndex, texture0);
        break;
    } case TREE: {
        char texture1[8] = {0x4,0xe,0x15,0xe,0x15,0xe,0x15,0x4}; // tree
        addCharToCGRAM(cgramIndex, texture1);
        break;
    } case HERO: {
        char texture2[8] = {0x0e, 0x11, 0x0e, 0x15, 0x0e, 0x04, 0x0a, 0x11}; // hero
        addCharToCGRAM(cgramIndex, texture2);
        break;
    } case ENEMY: {
        char texture3[8] = {0x1f, 0x15, 0x1b, 0x1f, 0xe, 0x15, 0xe, 0xa}; // enemy
        addCharToCGRAM(cgramIndex, texture3);
        break;
    } case HOUSE: {
        char texture4[8] = {0x4,0xe,0x1f,0x11,0x17,0x17,0x1f,0x6}; // house
        addCharToCGRAM(cgramIndex, texture4);
        break;
    } case WATER: {
        char texture5[8] = {0xa,0x15,0x0,0xa,0x15,0x0,0xa,0x15}; // water
        addCharToCGRAM(cgramIndex, texture5);
        break;
    } case CASTLE: {
        char texture6[8] = {0x15,0x15,0x1f,0x1f,0x15,0x1b,0x15,0x1f}; // castle
        addCharToCGRAM(cgramIndex, texture6);
        break;
    } case CHILD: {
        char texture7[8] = {0x0, 0x0, 0xe, 0x1b, 0x15, 0xe, 0x4, 0xa}; // child
        addCharToCGRAM(cgramIndex, texture7);
        break;
    } case CAVE: {
        char texture8[8] = {0x1f, 0x1f, 0x1b, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1f}; // cave
        addCharToCGRAM(cgramIndex, texture8);
        break;
    } case OLDMAN: {
        char texture9[8] = {0x6, 0x6, 0x2, 0x7, 0x1b, 0x1f, 0x17, 0x15}; // oldman
        addCharToCGRAM(cgramIndex, texture9);
        break;
    } case HORIZONTAL_PLANK: {
        char texture10[8] = {0x0, 0x0, 0x1f, 0x0, 0x1f, 0x0, 0x1f, 0x0}; // horizontal plank
        addCharToCGRAM(cgramIndex, texture10);
        break;
    } case VERTICAL_PLANK: {
        char texture11[8] = {0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15}; // vertical plank
        addCharToCGRAM(cgramIndex, texture11);
        break;
    } case UPPER_LEFT: {
        char texture12[8] = {0x0, 0x0, 0x1f, 0x10, 0x17, 0x14, 0x15, 0x15}; // upper left
        addCharToCGRAM(cgramIndex, texture12);
        break;
    } case UPPER_RIGHT: {
        char texture13[8] = {0x0, 0x0, 0x1f, 0x1, 0x1d, 0x5, 0x15, 0x15}; // upper right
        addCharToCGRAM(cgramIndex, texture13);
        break;
    } case LOWER_LEFT: {
        char texture14[8] = {0x15, 0x15, 0x15, 0x14, 0x17, 0x10, 0x1f, 0x0}; // lower left
        addCharToCGRAM(cgramIndex, texture14);
        break;
    } case LOWER_RIGHT: {
        char texture15[8] = {0x15, 0x15, 0x15, 0x5, 0x1d, 0x1, 0x1f, 0}; // lower right
        addCharToCGRAM(cgramIndex, texture15);
        break;
    } case EXIT: {
        char texture16[8] = {0x0, 0xe, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1f}; // exit
        addCharToCGRAM(cgramIndex, texture16);
        break;
    } case LEFT_ARC: {
        char texture17[8] = {0x1f, 0x1c, 0x18, 0x10, 0x10, 0x10, 0x10, 0x1f}; // left arc
        addCharToCGRAM(cgramIndex, texture17);
        break;
    } case RIGHT_ARC: {
        char texture18[8] = {0x1f, 0x7, 0x3, 0x1, 0x1, 0x1, 0x1, 0x1f}; // right arc
        addCharToCGRAM(cgramIndex, texture18);
        break;
    } case CAVE_WALL: {
        char texture19[8] = {0x13, 0x16, 0xd, 0x1d, 0x16, 0x1a, 0xd, 0x16}; // cave wall
        addCharToCGRAM(cgramIndex, texture19);
        break;
    } case SHOVEL: {
        char texture20[8] = {0xe, 0x1f, 0x1f, 0x1f, 0x4, 0x4, 0x4, 0xe}; // shovel
        addCharToCGRAM(cgramIndex, texture20);
        break;
    } case KEY: {
        char texture21[8] = {6, 4, 6, 4, 4, 0xe, 0xa, 0xe}; // key
        addCharToCGRAM(cgramIndex, texture21);
        break;
    } default:
        break;
    }
}

void addAllOldManHouseCharsToCGRAM() {
    char texture1[8] = {0x6, 0x6, 0x2, 0x7, 0x1b, 0x1f, 0x17, 0x15}; //oldman
    addCharToCGRAM(0, texture1);
    char texture2[8] = {0x0, 0x0, 0xe, 0x1b, 0x15, 0xe, 0x4, 0xa}; // children
    addCharToCGRAM(1, texture2);
    char texture3[8] = {0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15}; // vertical plank
    addCharToCGRAM(2, texture3);
    char texture4[8] = {0x0, 0x0, 0x1f, 0x0, 0x1f, 0x0, 0x1f, 0x0}; // horizontal plank
    addCharToCGRAM(3, texture4);
    char texture5[8] = {0x15, 0x15, 0x15, 0x5, 0x1d, 0x1, 0x1f, 0}; // lower right
    addCharToCGRAM(4, texture5);
    char texture6[8] = {0x15, 0x15, 0x15, 0x14, 0x17, 0x10, 0x1f, 0x0}; // lower left
    addCharToCGRAM(5, texture6);
    char texture7[8] = {0x0, 0x0, 0x1f, 0x10, 0x17, 0x14, 0x15, 0x15}; // upper left
    addCharToCGRAM(6, texture7);
    char texture8[8] = {0x0, 0x0, 0x1f, 0x1, 0x1d, 0x5, 0x15, 0x15}; // upper right 
    addCharToCGRAM(7, texture8);
}

void write_cgram_oldman(int entity) {
    shiftDisplayCursor(cursorY);
    for (int i = 0; i < cursorX+4; i++) {
        shiftDisplayCursor(eCRight);
    }
    
    switch (entity) {
    case OLDMAN: {
        writeAndUpdate(0);
        break;
    }
    case CHILD: {
        writeAndUpdate(1);
        break;
    }
    case VERTICAL_PLANK: {
        writeAndUpdate(2);
        break;
    }
    case HORIZONTAL_PLANK: {
        writeAndUpdate(3);
        break;
    }
    case LOWER_RIGHT: {
        writeAndUpdate(4);
        break;
    }
    case LOWER_LEFT: {
        writeAndUpdate(5);
        break;
    }
    case UPPER_LEFT: {
        writeAndUpdate(6);
        break;
    }
    case UPPER_RIGHT: {
        writeAndUpdate(7);
        break;
    }
    case HERO: {
        writeStringOnCursor("H", 1);
        break;
    }
    case EMPTY: {
        writeStringOnCursor(" ", 1);
        break;
    }
    case EXIT: {
        writeStringOnCursor("E", 1);
        break;
    }
    default:
        writeAndUpdate(6);
        break;
    }

}

void addAllMeadowCharsToCGRAM() {
    char texture1[8] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}; // empty
    addCharToCGRAM(0, texture1);
    char texture2[8] = {0x0e, 0x11, 0x0e, 0x15, 0x0e, 0x04, 0x0a, 0x11}; 
    addCharToCGRAM(1, texture2);
    char texture3[8] = {0x1f, 0x15, 0x1b, 0x1f, 0xe, 0x15, 0xe, 0xa};
    addCharToCGRAM(2, texture3);
    char texture4[8] = {0x0, 0x0, 0xe, 0x1b, 0x15, 0xe, 0x4, 0xa};
    addCharToCGRAM(3, texture4);
    char texture5[8] = {0x15, 0x15, 0x1f, 0x1f, 0x15, 0x1b, 0x15, 0x1f};
    addCharToCGRAM(4, texture5);
    char texture6[8] = {0x4, 0xe, 0x1f, 0x11, 0x17, 0x17, 0x1f, 0x6};
    addCharToCGRAM(5, texture6);
    char texture7[8] = {0x4, 0xe, 0x15, 0xe, 0x15, 0xe, 0x15, 0x4};
    addCharToCGRAM(6, texture7);
    char texture8[8] = {0xa, 0x15, 0x0, 0xa, 0x15, 0x0, 0xa, 0x15};
    addCharToCGRAM(7, texture8);
}

void write_cgram_meadow(int entity) {
    shiftDisplayCursor(cursorY);
    for (int i = 0; i < cursorX; i++) {
        shiftDisplayCursor(eCRight);
    }
    
    switch (entity) {
    case EMPTY: {
        writeStringOnCursor(" ", 1);
        break;
    }
    case HERO: {
        writeAndUpdate(1);
        break;
    }
    case ENEMY: {
        writeAndUpdate(2);
        break;
    }
    case CHILD: {
        writeAndUpdate(3);
        break;
    }
    case CASTLE: {
        writeAndUpdate(4);
        break;
    }
    case HOUSE: {
        writeAndUpdate(5);
        break;
    }
    case TREE: {
        writeAndUpdate(6);
        break;
    }
    case CAVE: {
        writeAndUpdate(5);
        break;
    }
    case WATER: {
        writeAndUpdate(7);
        break;
    }
    default:
        writeAndUpdate(6);
        break;
    }

}

void startScreen() {
	char control[6]={0x38,0x38,0x38,0xc,0x6,0x1};
    for(int i=0;i<6;i++) {
		controlAndUpdate(control[i]);
    }
}

void pulseDown() {
    PORTDbits.RD4=1;
    PORTDbits.RD4=0;
}

void prepWriteAscii() {
    PORTBbits.RB15 = 1; //rs=1 means control rs=0 means ascii
    PORTDbits.RD5 = 0; //w=0 low to write high to read (only in busy do we read)
}

void prepSendControl() {
    PORTBbits.RB15 = 0; //rs=1 means control rs=0 means ascii
    PORTDbits.RD5 = 0; //w=0 low to write high to read (only in busy do we read)
}

void controlAndUpdate(int ctl) {
    prepSendControl();
    PORTE = ctl;
    pulseDown();
    busy();
}

void writeAndUpdate(int ctl) {
    prepWriteAscii();
    PORTE = ctl;
    pulseDown();
    busy();
}

void writeStringOnCursor(char* string, int len) {
    for(int i = 0; i < len; i++) {
        writeAndUpdate(string[i]);
    }
}

void shiftDisplayCursor(eShiftDirections d) {
    controlAndUpdate(d);
}

void clearLine(eShiftDirections d) {
    shiftDisplayCursor(d);
    writeStringOnCursor("                 ", 17);
}

void clearScreen() {
    controlAndUpdate(0x1);
}

void displayTextBillboardForm(char str[SIZE], int len) {
    char* string = str;
    clearLine(eCDown);
    shiftDisplayCursor(eCDown);
    for (int i = 0; i < billboardIndexer; i++) {
        shiftDisplayCursor(eCRight);
    }
    writeStringOnCursor(string, len);
    if (billboardDirection && 16 - billboardIndexer - len <= 0) {
        billboardDirection = 0;
        return;
    } else if (billboardDirection && 16 - billboardIndexer - len != 0) {
        billboardIndexer++;
        return;
    } else if (!billboardDirection && billboardIndexer <= 0) {
        billboardDirection = 1;
        return;
    } else {
        billboardIndexer--;
        return;
    }
}

void displayTextShiftingFromRight(char* string, int len) {
    clearLine(eCUp);
    shiftDisplayCursor(eCUp);
    for (int i = 0; i < topModeIndexer; i++) {
        shiftDisplayCursor(eCRight);
    }
    writeStringOnCursor(string, len);
    topModeIndexer = (topModeIndexer > 0) ?  topModeIndexer - 1 : 0;
}

void stringConcat(char* destination, const char* source) {
    // Find the end of the destination string
    while (*destination != '\0') {
        destination++;
    }
    // Append characters from the source string
    while (*source != '\0') {
        *destination = *source;
        destination++;
        source++;
    }
    // Add the null terminator at the end
    *destination = '\0';
}

void setBillString(char* string, int len) {
    int i;
    for(i = 0; i < len; i++) {
        billStr[i] = string[i];
    }
    billStr[i] = '\0';
}


void busy(void) {
    char RD,RS;
    int STATUS_TRISE;
    int portMap;
    RD = PORTDbits.RD5;
    RS = PORTBbits.RB15;
    STATUS_TRISE = TRISE;
	PORTDbits.RD5 = 1; //w/r
	PORTBbits.RB15 = 0; //rs 
    portMap = TRISE;
	portMap |= 0x80;
	TRISE = portMap;
    
    do {
        PORTDbits.RD4=1;//enable=1
        PORTDbits.RD4=0;//enable=0
    } while(PORTEbits.RE7); // BF ?????

    PORTDbits.RD5=RD; 
    PORTBbits.RB15=RS;
    TRISE=STATUS_TRISE;   
}

#endif