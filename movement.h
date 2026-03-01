#include "def.h"
#include "game_def.h"
#ifndef MOVEMENT
#define MOVEMENT

eShiftDirections btn_pressed();

void take_action(eShiftDirections dir, int sizex, int sizey, int scene[sizey][sizex], eState state) {
	switch (dir) {
	case eCRight:
		if (!is_walkable(scene[hero.posy][hero.posx+1]))
			break;
		scene[hero.posy][hero.posx] = EMPTY;
		hero.posx++;
		scene[hero.posy][hero.posx] = HERO;
		break;
	case eCLeft:
		if (!is_walkable(scene[hero.posy][hero.posx-1]))
			break;
		scene[hero.posy][hero.posx] = EMPTY;
		hero.posx--;
		scene[hero.posy][hero.posx] = HERO;
		break;
	case eCUp:
		if (!is_walkable(scene[hero.posy-1][hero.posx])) {
			if (hero.line) {
				break;
			} else {
				hero.line = !hero.line;
				break;
			}
		}
		scene[hero.posy][hero.posx] = EMPTY;
		hero.posy--;
		hero.line = !hero.line;
		scene[hero.posy][hero.posx] = HERO;
		break;
	case eCDown:
		if (!is_walkable(scene[hero.posy+1][hero.posx])) {
			if (hero.line) {
				hero.line = !hero.line;
				break;
			} else {
				break;
			}
		}
		scene[hero.posy][hero.posx] = EMPTY;
		hero.posy++;
		hero.line = !hero.line;
		scene[hero.posy][hero.posx] = HERO;
		break;
	case eCCenter:
		check_actionable_blocks(sizex, sizey, scene, state);
		break;
	default:
		break;
	}
}

void check_actionable_blocks(int sizex, int sizey, int scene[sizey][sizex], eState state) {
    int directions[4][2] = {
        {0, 1},  // Right
        {0, -1}, // Left
        {-1, 0}, // Up
        {1, 0}   // Down
    };

    for (int d = 0; d < 4; d++) {
        int newY = hero.posy + directions[d][0];
        int newX = hero.posx + directions[d][1];

        switch (scene[newY][newX]) {
        case ENEMY:
            mode = eFight;
			switch (state) {
			case eMaze:
				for (int i = 0; i < MEADOW_ENEMIES; i++) {
					if (meadow_enemies[i].posx == newX && meadow_enemies[i].posy == newY ) {
						cur_enemy = meadow_enemies[i];
						return;
					}
				}
				break;
			case eCave:
				for (int i = 0; i < CAVE_ENEMIES; i++) {
					if (cave_enemies[i].posx == newX && cave_enemies[i].posy == newY ) {
						cur_enemy = cave_enemies[i];
						return;
					}
				}
				break;
			default:
				break;
			}
            break;
        case HOUSE:
			if (newX == 12 && newY == 3) { // the oldmans house
				mode = eOldManHouse;
				hero.state = eOldManHouse;
				meadow[hero.posy][hero.posx] = EMPTY;
				hero.posy = 1;
				hero.posx = 1;
				oldman_house[hero.posy][hero.posx] = HERO;
			} else if (newX == 11 && newY == 13) {
				if (hero.key) {
					mode = eChildHouse;
					hero.state = eChildHouse;
					meadow[hero.posy][hero.posx] = EMPTY;
					hero.posy = 1;
					hero.posx = 1;
					child_house[hero.posy][hero.posx] = HERO;
				} else {
					clearScreen();
					writeStringOnCursor("need key", 8);
					for (int i = 0; i < 1012000; i++);
					clearScreen();
				}
			}
			
			break;
		case CAVE:
			mode = eCave; 
			hero.state = eCave;
			meadow[hero.posy][hero.posx] = EMPTY;
			hero.posy = 8;
			hero.posx = 8;
			cave[hero.posy][hero.posx] = HERO;
            break;
		case LEFT_ARC:
			mode = eMaze;
			hero.state = eMaze;
			cave[hero.posy][hero.posx] = EMPTY;
			hero.posy = 8;
			hero.posx = 1;
			meadow[hero.posy][hero.posx] = HERO;
			break;
		case RIGHT_ARC:
			mode = eMaze;
			hero.state = eMaze;
			cave[hero.posy][hero.posx] = EMPTY;
			hero.posy = 8;
			hero.posx = 1;
			meadow[hero.posy][hero.posx] = HERO;
			break;
        case CHILD:
			if (state == eOldManHouse) {
				break;
			}
			oldman_house[children_positions[hero.children][1]][children_positions[hero.children][0]] = CHILD;
			scene[newY][newX] = EMPTY;
			hero.children++;
            break;
		case EXIT:
			mode = eMaze;
			hero.state = eMaze;
			oldman_house[hero.posy][hero.posx] = EMPTY;
            if (state == eChildHouse) {
                hero.posy = 12;
                hero.posx = 11;
            } else {
                hero.posy = 4;
                hero.posx = 12;
            }
			meadow[hero.posy][hero.posx] = HERO;
			break;
		case OLDMAN:
			clearScreen();
			switch (hero.children) {
			case 0:
				writeStringOnCursor("saved 0 children", 16);
				break;
			case 1:
				writeStringOnCursor("saved 1 child", 16);
				break;
			case 2:
				writeStringOnCursor("saved 2 children", 16);
				break;
			case 3:
				writeStringOnCursor("saved 3 children", 16);
				break;
			case 4:
				writeStringOnCursor("saved everyone!", 15);
				shiftDisplayCursor(eCDown);
				writeStringOnCursor("thank you", 9);
				for (int k = 0; k < 1512000; k++);
				clearScreen();
				writeStringOnCursor("notes to castle:", 16);
				shiftDisplayCursor(eCDown);
				writeStringOnCursor(the_notes, NUM_NOTES);
				for (int k = 0; k < 1512000; k++);
				break;
			default:
				break;
			}
			for (int i = 0; i < 1012000; i++);
			clearScreen();
			break;
		case SHOVEL:
			hero.shovel = 1;
			scene[newY][newX] = EMPTY;
			break;
		case WATER:
			if (hero.shovel) {
				scene[newY][newX] = EMPTY;
			}
			break;
		case KEY:
			hero.key = 1;
			scene[newY][newX] = EMPTY;
			break;
		case CASTLE:
			mode = eCastleEnter;
			break;
        default:
            break;
        }
    }
}

int is_walkable(int block) {
	return block == EMPTY;
}

void show_all_maze() {
//	upper_row = 0;
	for (int i = 0; i < 14; i++) {
		print_maze_section();
//		upper_row++;
		for (int j = 0; j < 1500000; j++);
	}
}

int find_index_in_dictionary(int* dict, int size, int value) {
	for (int i = 0; i < size; i++) {
		if (i % 2 == 1) {
			continue; // Skip odd indices
		}
		
		if (dict[i] == value) {
			return dict[i + 1]; // Return the cgindex associated with the value
		}
	}
	return -1; // Not found
}

void update_cgram_dictionary(int* dict, int size, int value, int cgindex) {
	for (int i = 0; i < size; i++) {
		if (i % 2 == 1) {
			continue; // Skip odd indices
		}
		
		if (dict[i] == value) {
			dict[i + 1] = cgindex; // Update the cgindex associated with the value
			return;
		}
	}
}

void print_scene_dyn(int sizex, int sizey, int maze[sizey][sizex], int offset) {
	int bound = (hero.line) ? hero.posy : hero.posy + 1;
	int start_i = (hero.line) ? hero.posy - 1 : hero.posy;
	// creating a dictionary linking the maze assets (HERO, ENEMY, etc.) to their cgram indexes
	int cgindex = 0;
	int dictionary[NUM_TYPES*2] = {EMPTY, -1, TREE, -1, HERO, -1, ENEMY, -1, OLDMAN, -1, CHILD, -1, HOUSE, -1, CAVE, -1, WATER, -1, CASTLE, -1, EXIT, -1, LOWER_LEFT, -1, LOWER_RIGHT, -1, UPPER_LEFT, -1, UPPER_RIGHT, -1, HORIZONTAL_PLANK, -1, VERTICAL_PLANK, -1, CAVE_WALL, -1, LEFT_ARC, -1, RIGHT_ARC, -1, SHOVEL, -1, KEY, -1};
	for (int i = start_i; i <= bound; i++) {
		for (int j = 0; j < sizex; j++) {
			int entity = maze[i][j];
			int cgi = find_index_in_dictionary(dictionary, NUM_TYPES*2, entity);
			if (cgi == -1) {
				addTextureToCGRAM(cgindex, entity);
				update_cgram_dictionary(dictionary, NUM_TYPES*2, entity, cgindex);
				shiftDisplayCursor(cursorY);
				for (int i = 0; i < cursorX+offset; i++) {
					shiftDisplayCursor(eCRight);
				}
				writeAndUpdate(find_index_in_dictionary(dictionary, NUM_TYPES*2, entity));
				cgindex++;
			} else {
				shiftDisplayCursor(cursorY);
				for (int i = 0; i < cursorX+offset; i++) {
					shiftDisplayCursor(eCRight);
				}
				writeAndUpdate(find_index_in_dictionary(dictionary, NUM_TYPES*2, entity));
			}
			cursorX++;
		}
		cursorY = eCDown;
		cursorX = 0;
	}
	cursorY = eCUp;
	cursorX = 0;
}

void print_oldman_house() {
	int bound = (hero.line) ? hero.posy : hero.posy + 1;
	int start_i = (hero.line) ? hero.posy - 1 : hero.posy;
	for (int i = start_i; i <= bound; i++) {
		for (int j = 0; j < 8; j++) {
			write_cgram_oldman(oldman_house[i][j]);
			cursorX++;
		}
		cursorY = eCDown;
		cursorX = 0;
	}
	cursorY = eCUp;
	cursorX = 0;
}

void print_maze_section() {
	int bound = (hero.line) ? hero.posy : hero.posy + 1;
	int start_i = (hero.line) ? hero.posy - 1 : hero.posy;
	for (int i = start_i; i <= bound; i++) {
		for (int j = 0; j < 16; j++) {
			write_cgram_meadow(meadow[i][j]);
			cursorX++;
		}
		cursorY = eCDown;
		cursorX = 0;
	}
	cursorY = eCUp;
	cursorX = 0;
}

eShiftDirections btn_pressed() {
	for (int i = 0; i < 140000; i++);
    if (PORTBbits.RB1) {
        return eCUp; // Up
    } else if (PORTAbits.RA15) {
        return eCDown; // Down
    } else if (PORTBbits.RB0) {
        return eCLeft; // Left
    } else if (PORTBbits.RB8) {
        return eCRight; // Right
    } else if (PORTFbits.RF0) {
        return eCCenter; // Center
    }
}

#endif