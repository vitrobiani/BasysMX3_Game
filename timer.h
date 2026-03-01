#include "def.h"
#ifndef TIMER
#define TIMER
#define CLK_SPEED 80000000
#define LOWER_16_BITS 0x0000FFFF
#define UPPER_16_BITS 0xFFFF0000

void set_tmr(int tmr_num, double seconds, int tgate, int tcs, int ps);
void init_prescaler(int ps, void (*ps_set)(int, int, int));
void TMR1_PS(int ps0, int ps1, int ps2);
void TMR2_PS(int ps0, int ps1, int ps2);
void TMR3_PS(int ps0, int ps1, int ps2);
void TMR4_PS(int ps0, int ps1, int ps2);
void TMR5_PS(int ps0, int ps1, int ps2);

void turn_tmr_off(int tmr_num) {
	switch (tmr_num) {
	case 1:
		T1CONbits.ON = 0; // turn off timer 1
		break;
	case 2:
		T2CONbits.ON = 0; // turn off timer 2
		break;
	case 3:
		T3CONbits.ON = 0; // turn off timer 3
		break;
	case 4:
		T4CONbits.ON = 0; // turn off timer 4
		break;
	case 5:
		T5CONbits.ON = 0; // turn off timer 5
		break;
	default:
		break;
	}
}
void turn_all_tmr_off() {
	T1CONbits.ON = 0; // turn off timer 1
	T2CONbits.ON = 0; // turn off timer 2
	T3CONbits.ON = 0; // turn off timer 3
	T4CONbits.ON = 0; // turn off timer 4
	T5CONbits.ON = 0; // turn off timer 5
}

void set_interupt_tmr(int tmr_num, double seconds, int tgate, int tcs, int ps, int priority, int subpriority) {
	// for a singular timer on a 256 prescaler the max time is around 0.4 seconds ((2^17-1) 131071 / 312500 = .4194)
	// for a 32 bit timer on a 256 prescaler the max time is around 13743 seconds (458 minutes) ((2^33-1) 8589934591 / 312500 = 27487.7)
	set_tmr(tmr_num, seconds, tgate, tcs, ps);
	switch (tmr_num) {
	case 1:
		IPC1bits.T1IP = priority;      	// priority
		IPC1bits.T1IS = subpriority;    // subpriority
		IFS0bits.T1IF = 0; 				// clearing the interrupt flag
		IEC0bits.T1IE = 1; 				// interrupt enable bit 
		break;
	case 2:
		IPC2bits.T2IP = priority;      	// priority
		IPC2bits.T2IS = subpriority;    // subpriority
		IFS0bits.T2IF = 0;
		IEC0bits.T2IE = 1; 				// interrupt enable bit 
		break;
	case 3:
		IPC3bits.T3IP = priority;      	// priority
		IPC3bits.T3IS = subpriority;    // subpriority
		IFS0bits.T3IF = 0;
		IEC0bits.T3IE = 1; 				// interrupt enable bit 
		break;
	case 4:
		IPC4bits.T4IP = priority;      	// priority
		IPC4bits.T4IS = subpriority;    // subpriority
		IFS0bits.T4IF = 0;
		IEC0bits.T4IE = 1; 				// interrupt enable bit 
		break;
	case 5:
		IPC5bits.T5IP = priority;       // priority
		IPC5bits.T5IS = subpriority;    // subpriority
		IFS0bits.T5IF = 0;
		IEC0bits.T5IE = 1; 				// interrupt enable bit 
		break;
	case 23:
		IFS0bits.T2IF = 0;				// clear the interrupt flag
		IFS0bits.T3IF = 0;
		IPC3bits.T3IP = priority;       // priority
		IPC3bits.T3IS = subpriority;    // subpriority
		IEC0bits.T3IE = 1; 				// interrupt enable bit 
		break;
	case 45:
		IFS0bits.T4IF = 0;				// clear the interrupt flag
		IFS0bits.T5IF = 0;
		IPC5bits.T5IP = priority;       // priority
		IPC5bits.T5IS = subpriority;    // subpriority
		IEC0bits.T5IE = 1; 				// interrupt enable bit 
		break;
	
	default:
		break;
	}
	INTCONbits.MVEC=1; // vector interrupt
	IPTMR=0; // INTERRUPT PROXIMITY TIMER REGISTER
	asm("ei");//on interrupt
}

void set_tmr(int tmr_num, double seconds, int tgate, int tcs, int ps) {
	long long pr = ((CLK_SPEED/ps)*seconds);
	switch (tmr_num) {
	case 1:
		T1CONbits.ON=0;				// turn the timer off
		TMR1 = 0;	                // initialize count to 0
		init_prescaler(ps, TMR1_PS);
		T1CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T1CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		PR1 = pr & 0x0000FFFF;		// taking the lower bits of the long long
		T1CONbits.ON = 1;       	// turn on Timer1
		break;
	case 2:
		T2CONbits.ON=0;				// turn the timer off
		TMR2 = 0;	                // initialize count to 0
		init_prescaler(ps, TMR2_PS);
		T2CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T2CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		PR2 = pr & 0x0000FFFF;		// taking the lower bits of the long long
		T2CONbits.ON = 1;       	// turn on Timer1
		break;
	case 3:
		T3CONbits.ON=0;				// turn the timer off
		TMR3 = 0;	                // initialize count to 0
		init_prescaler(ps, TMR3_PS);
		T3CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T3CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		PR3 = pr & 0x0000FFFF;		// taking the lower bits of the long long
		T3CONbits.ON = 1;       	// turn on Timer1
		break;
	case 4:
		T4CONbits.ON=0;				// turn the timer off
		TMR4 = 0;               	// initialize count to 0
		init_prescaler(ps, TMR4_PS);
		T4CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T4CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		PR4 = pr & 0x0000FFFF;
		T4CONbits.ON = 1;       	// turn on Timer1
		break;
	case 5:
		T5CONbits.ON=0;				// turn the timer off
		TMR5 = 0;               	// initialize count to 0
		init_prescaler(ps, TMR5_PS);
		T5CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T5CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		PR5 = pr & 0x0000FFFF;
		T5CONbits.ON = 1;       	// turn on Timer1
		break;
	case 23:
		T2CONbits.ON=0;				// turn the timers off
		T3CONbits.ON=0;
		TMR2 = 0;					// set timers to 0
		TMR3 = 0;
		init_prescaler(ps, TMR2_PS);
		T2CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T2CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		T2CONbits.T32=1; 			// mode 32bit
		PR2 = pr & 0x0000FFFF;
		PR3 = (pr & 0xFFFF0000) >> 16;
		T2CONbits.ON = 1;       	// turn on Timer1
		break;
	case 45:
		T4CONbits.ON=0;				// turn the timers off
		T5CONbits.ON=0;
		TMR4 = 0;					// set timers to 0
		TMR5 = 0;
		init_prescaler(ps, TMR4_PS);
		T4CONbits.TGATE = tgate;    // 0: not gated input (the default)
		T4CONbits.TCS = tcs;        // 0: internal clock PCBLK input (the default)
		T4CONbits.T32=1; 			// mode 32bit
		PR4 = pr & 0x0000FFFF;
		PR5 = (pr & 0xFFFF0000) >> 16;
		T4CONbits.ON = 1;       	// turn on Timer1
		break;
	default:
		break;
	}
}

void init_prescaler(int ps, void (*ps_set) (int, int, int)) {
	// The clock's speed is 80Mh (80,000,000 ticks per second)
	// the prescaler will set for how many internal clock ticks will the timer increament 1
	// if the prescaler is 256 then every 256 ticks of the internal clock the timer will ++ himself
	// so 312,500 timer ticks per second (80,000,000 / 256)
	switch (ps) {
	case 256:
		(*ps_set)(1,1,1);
		break;
	case 64:
		(*ps_set)(1,1,0);
		break;
	case 32:
		(*ps_set)(1,0,1);
		break;
	case 16:
		(*ps_set)(1,0,0);
		break;
	case 8:
		(*ps_set)(0,1,1);
		break;
	case 4:
		(*ps_set)(0,1,0);
		break;
	case 2:
		(*ps_set)(0,0,1);
		break;
	case 1:
		(*ps_set)(0,0,0);
		break;
	default:
		(*ps_set)(1,1,1); // default 256
		break;
	}
}

void TMR1_PS(int ps0, int ps1, int ps2) {
	T1CONbits.TCKPS0 = ps0;
	T1CONbits.TCKPS1 = ps1 & ps2;
}

void TMR2_PS(int ps0, int ps1, int ps2) {
	T2CONbits.TCKPS0 = ps0;
	T2CONbits.TCKPS1 = ps1;
	T2CONbits.TCKPS2 = ps2;
}

void TMR3_PS(int ps0, int ps1, int ps2) {
	T3CONbits.TCKPS0 = ps0;
	T3CONbits.TCKPS1 = ps1;
	T3CONbits.TCKPS2 = ps2;
}

void TMR4_PS(int ps0, int ps1, int ps2) {
	T4CONbits.TCKPS0 = ps0;
	T4CONbits.TCKPS1 = ps1;
	T4CONbits.TCKPS2 = ps2;
}

void TMR5_PS(int ps0, int ps1, int ps2) {
	T5CONbits.TCKPS0 = ps0;
	T5CONbits.TCKPS1 = ps1;
	T5CONbits.TCKPS2 = ps2;
}

#endif // MACRO