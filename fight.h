#include "def.h"
#include "game_def.h"
#include "screen.h"
#include "timer.h"
#include "interrupts.h"
#include "analog.h"
#ifndef FIGHT
#define FIGHT

int fight_end_check_activate() {
    clearScreen();
    if (cur_enemy.hp <= 0 || hero.hp <= 0) {
        mode = hero.state;
        clearScreen();
        writeStringOnCursor("fight ended", 11);
        for(int i = 0; i < 1012000; i++);
        shiftDisplayCursor(eCDown);
        if (cur_enemy.hp <= 0) {
            writeStringOnCursor("enemy defeated", 14);
            switch (hero.state) { 
            case eMaze:
                meadow[cur_enemy.posy][cur_enemy.posx] = EMPTY;
                break;
            case eCave:
                cave[cur_enemy.posy][cur_enemy.posx] = EMPTY;
                break;
            case eOldManHouse:
                oldman_house[cur_enemy.posy][cur_enemy.posx] = EMPTY;
                break;
            default:
                break;
            }
            meadow[cur_enemy.posy][cur_enemy.posx] = EMPTY;
        } else if (hero.hp <= 0) {
            writeStringOnCursor("you are dead", 12);
            hero_alive = 0;
        }
        for(int i = 0; i < 1012000; i++);
        turn_off_segment_display();
        return 1;
    }
    return 0;
}


void render_fight_screen() {
    switch (cur_enemy.type) { 
    case sw:
        switch_fight();
        break;
    case anl:
        analog_fight();
        break;
    default:
        break;
    }
}

void init_analog_fight() {
    clearScreen();
    ADC_Init();
    hero_timer_hit = 0;
    seven_segment_counter = 15;
    int write_once = 0;
    int x = ADC_AnalogRead(2);

    while (x > 0) {
        x = ADC_AnalogRead(2);
        PORTA=x/4;
        if (write_once) {
            continue;
        } else {
            writeStringOnCursor("set anlg to 0", 13);
            write_once = 1;
        }
    }
}

void analog_fight() {
    clearScreen();
    writeStringOnCursor("analog fight", 12);
    shiftDisplayCursor(eCDown);
    writeStringOnCursor("set anlg to num", 15);
    for (int i = 0; i < 412000; i++);
    char str[3] = {'0', '0', '0'};
    int target = random_int(0, 255);
    str[0] = '0' + (target/100);
    str[1] = '0' + ((target/10) % 10);
    str[2] = '0' + (target % 10);

    clearScreen();
    init_analog_fight();
    writeStringOnCursor("set to this num:", 12);
    shiftDisplayCursor(eCDown);
    writeStringOnCursor(str, 3);
    int x = ADC_AnalogRead(2);
    turn_all_tmr_off();
    set_interupt_tmr(45, 1, 0, 0, 256, 6, 3);
    while (1) {
        displayNumber(seven_segment_counter);
        x = ADC_AnalogRead(2);
        PORTA=x/4;
        if ((x/4) == target) {
            turn_all_tmr_off();
            clearScreen();
            writeStringOnCursor("enemy defeated", 13);
            cur_enemy.hp -= 100;
            for (int k = 0; k < 120000; k++);
            fight_end_check_activate();
            PORTA = 0x00;
            break;
        }

        if (hero_timer_hit) {
            turn_all_tmr_off();
            hero_timer_hit = 0;
            clearScreen();
            writeStringOnCursor("time is up", 10);
            shiftDisplayCursor(eCDown);
            writeStringOnCursor("hero damaged", 12);
            for (int k = 0; k < 120000; k++);
            hero.hp -= 50;
            break;
        }
    }
    
}

int game_amount = 4; // amount of games
// first number is the amount of lights to be pressed
int games[4][7] = {
    {3, 0, 1, 2, 0, 0, 0},
    {4, 1, 5, 3, 7, 0, 0},
    {5, 2, 0, 1, 6, 7, 0},
    {6, 3, 2, 7, 5, 6, 4}
};
int active_switches[8] = {0,0,0,0,0,0,0,0}; 


void swtch_fight_play_lights(int game_num) {
    clearScreen();
    writeStringOnCursor("watch the lights", 16);
    for (int i = 1; i <= games[game_num][0]; i++) {
        led_lightup(games[game_num][i]);
    }
    clearScreen();
}

void switch_fight() {
    clearScreen();
    writeStringOnCursor("fight 10 sec", 12);
    shiftDisplayCursor(eCDown);
    writeStringOnCursor("light follow", 12);
    for (int i = 0; i < 1512000; i++);
    for (int i = 0; i < game_amount; i++) {
        turn_all_tmr_off();
        init_sw_fight();

        if (fight_end_check_activate()) {
            return;
        }

        swtch_fight_play_lights(i);

        clearScreen();
        set_interupt_tmr(45, 1, 0, 0, 256, 6, 3);
        int pos = 1;
        int write_once = 0;
        while (1) {
            displayNumber(seven_segment_counter);
            if (!write_once) {
                writeStringOnCursor("turn switches on", 16);
                shiftDisplayCursor(eCDown);
                writeStringOnCursor("like the lights", 15);
                write_once = 1;
            }
            if (hero_timer_hit) {
                turn_all_tmr_off();
                hero_timer_hit = 0;
                clearScreen();
                writeStringOnCursor("time is up", 10);
                shiftDisplayCursor(eCDown);
                writeStringOnCursor("hero damaged", 12);
                for (int k = 0; k < 2120000; k++);
                hero.hp -= 35;
                break;
            }
            
            swch_listen();
            if (pos <= games[i][0] && active_switches[games[i][pos]] == 1) {
                pos++;
            }
            
            if(pos > games[i][0]) {
                // checking no other switches are pressed
                turn_all_tmr_off();
                clearScreen();
                if (!did_hero_miss_sw_fight(i)) {
                    cur_enemy.hp -= 50;
                    writeStringOnCursor("enemy damaged", 13);
                }
                for (int k = 0; k < 2120000; k++);
                break;
            }
            displayNumber(seven_segment_counter);
        }
    }
}

int did_hero_miss_sw_fight(int game_num) {
    for (int k = 0; k < 8; k++) {
        if (active_switches[k] == 1 && !is_k_in_array(k, games[game_num], games[game_num][0])) {
            hero.hp -= 50;
            writeStringOnCursor("wrong switch", 12);
            shiftDisplayCursor(eCDown);
            writeStringOnCursor("hero damaged", 12);
            return 1;
        }   
    } 
    return 0;
}

int is_k_in_array(int k, int* arr, int size) {
    for (int i = 1; i <= size; i++) {
        if (arr[i] == k) {
            return 1;
        }
    }
    return 0;
}

void init_sw_fight() {
    clearScreen();
    hero_timer_hit = 0;
    seven_segment_counter = 10;
    int write_once = 0;
    while (!check_all_swchs_are_down()) {
        if (write_once) {
            continue;
        } else {
            writeStringOnCursor("lower all swchs", 15);
            write_once = 1;
        }
    }
    clearScreen();
}

int check_all_swchs_are_down() {
    return !PORTFbits.RF3  // SW0
        && !PORTFbits.RF5  // SW1
        && !PORTFbits.RF4  // SW2
        && !PORTDbits.RD15 // SW3
        && !PORTDbits.RD14 // SW4
        && !PORTBbits.RB11 // SW5
        && !PORTBbits.RB10 // SW6
        && !PORTBbits.RB9; // SW7
}

void swch_listen() {
    active_switches[0] = PORTFbits.RF3;
    active_switches[1] = PORTFbits.RF5;
    active_switches[2] = PORTFbits.RF4;
    active_switches[3] = PORTDbits.RD15;
    active_switches[4] = PORTDbits.RD14;
    active_switches[5] = PORTBbits.RB11;
    active_switches[6] = PORTBbits.RB10;
    active_switches[7] = PORTBbits.RB9;
}

void led_lightup(int led_number) {
    switch (led_number) {
    case 0:
        PORTA = 0x01; // LED0
        break;
    case 1:
        PORTA = 0x02; // LED1
        break;
    case 2:
        PORTA = 0x04; // LED2
        break;
    case 3:
        PORTA = 0x08; // LED3
        break;
    case 4: 
        PORTA = 0x10; // LED4
        break;
    case 5:
        PORTA = 0x20; // LED5
        break;
    case 6:
        PORTA = 0x40; // LED6
        break;
    case 7:
        PORTA = 0x80; // LED7
        break;
    default:
        break;
    }
    for (int i = 0; i < 1500000; i++);
    PORTA = 0x00; // Turn off all LEDs
}

#endif