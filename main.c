#include "def.h"
#include "game_def.h"
#include "screen.h"
#include "keypad.h"
#include "led.h"
#include "maze.h"
#include "movement.h"
#include "fight.h"
#include "timer.h"
#include "interrupts.h"
#include "segment_display.h"

int game_over = 0;

void main(void) {
	configurations();
	startScreen();
	RGB_turn_off();
	turn_off_segment_display();
	set_interupt_tmr(1, 0.03, 0, 0, 256, 7, 3);
	set_interupt_tmr(3, 0.07, 0, 0, 256, 7, 3);

	while(1) {
		clearScreen();
		if (hero.hp <= 0) {
			writeStringOnCursor("you are dead", 12);
			for(int i = 0; i < 1000000; i++);
			continue;
		}
        if(PORTFbits.RF5){
			meadow[hero.posy][hero.posx] = EMPTY;
            hero.posy = 8;
            hero.posx = 1;
			meadow[hero.posy][hero.posx] = HERO;
        }
		if (game_over) {
			break;
		}

		main_switch_case();
	}
	writeStringOnCursor("CONGRATULATIONS!", 16);
	shiftDisplayCursor(eCDown);
	writeStringOnCursor("    YOU WON!", 12);
}

void main_switch_case() {
	switch (mode) {
	case eMaze:
		mode_activation(16, 15, meadow, 0, eMaze);
		break;
	case eFight:
		render_fight_screen();
		break;
	case eDead:
		writeStringOnCursor("you are dead", 12);
		break;
	case eOldManHouse:
		mode_activation(8, 6, oldman_house, 4, eOldManHouse);
		break;
	case eCave:
		mode_activation(16, 10, cave, 0, eCave);
		break;
	case eChildHouse:
		mode_activation(8, 6, child_house, 4, eChildHouse);
		break;
	case eCastleEnter:
		castle_enter();
		break;
	case eCastle:
		game_over = 1;
		clearScreen();
		break;
	default:
		break;
	}
}

void mode_activation(int sizex, int sizey, int maze[sizey][sizex], int offset, eState state) {
	if (PORTFbits.RF3) {
		render_hero_menu();
	} else {
		print_scene_dyn(sizex, sizey, maze, offset);
		take_action(btn_pressed(), sizex, sizey, maze, state);
	}

}

void castle_enter() {
	clearScreen();
	writeStringOnCursor("Play The Notes", 14);
	shiftDisplayCursor(eCDown);
	writeStringOnCursor("quit: <btnc>", 12);
	for(int i = 0; i < 1000000; i++);
	int pos = 0;
	while (1) {
		if(btn_pressed() == eCCenter) {
			mode = eMaze;
			hero.state = eMaze;
			break;
		}
		keypad_to_string();
		if (pressed_key_str[0] == the_notes[pos]) {
			pos++;
			if (pos == NUM_NOTES) {
				mode = eCastle;
				hero.state = eCastle;
				clearScreen();
				for(int i = 0; i < 1000000; i++);
				break;
			}
		} else if (pos >= 1 && pressed_key_str[0] == the_notes[pos-1]) {
			continue;
		} else {
			pos = 0;
		}
	}

}