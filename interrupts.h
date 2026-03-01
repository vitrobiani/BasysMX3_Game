#include "def.h"
#include "led.h"
#include "game_def.h"
#include "segment_display.h"
#ifndef INTERRUPTS
#define INTERRUPTS


void __ISR(_TIMER_1_VECTOR, ipl7auto) Timer1SR(void);
void __ISR(_TIMER_1_VECTOR, ipl7) Timer1SR(void) {
    _rand1++;
    IFS0bits.T1IF = 0;
}

void __ISR(_TIMER_3_VECTOR, ipl7auto) Timer3SR(void);
void __ISR(_TIMER_3_VECTOR, ipl7) Timer3SR(void) {
    _rand3++;
    IFS0bits.T3IF = 0;
}

// void __ISR(_TIMER_3_VECTOR, ipl7auto) Timer23SR(void); 
// void __ISR(_TIMER_3_VECTOR, ipl7) Timer23SR(void) {            
//     RGB_turn_red();
//     mode = eMaze;
//     writeStringOnCursor("time is up", 10);
//     shiftDisplayCursor(eCDown);
//     writeStringOnCursor("hero damaged", 12);
//     for (int i = 0; i < 100000; i++);
//     hero.hp -= 50;
//     IFS0bits.T3IF = 0;
// }

void __ISR(_TIMER_5_VECTOR, ipl6auto) Timer45SR(void); 
void __ISR(_TIMER_5_VECTOR, ipl6) Timer45SR(void) {            
    if (seven_segment_counter <= 0) {
        seven_segment_counter = 10;
        hero_timer_hit = 1;
    }
    seven_segment_counter--;
    IFS0bits.T5IF = 0;
}



#endif