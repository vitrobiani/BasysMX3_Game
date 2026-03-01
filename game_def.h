#include "def.h"
#ifndef GAMEDEF
#define GAMEDEF

typedef enum {
    eMaze, eFight, eDead, eOldManHouse, eCave, eCastle, eCastleEnter, eChildHouse
} eStates;

int mode = eMaze;

typedef struct{
    int hp;
    eStates state;
	int posy;
	int posx;
	int line; // 0 for upper 1 for lower
    int children;  
    int shovel;
    int key;
} Hero;
Hero hero = {100, eMaze, 2, 1, 1, 0, 0, 0};
int hero_alive = 1;

typedef enum {
    sw, btn, kpad, anl, numOfFightTypes
} eFightType;

char* eFightStr[numOfFightTypes] = {
   "sw fight", "btn fight", "kpad fight", "anl fight"
};

typedef struct {
    int hp;
	int posy;
	int posx;
    eFightType type;
}Enemy;

#define MEADOW_ENEMIES 2
Enemy meadow_enemies[MEADOW_ENEMIES] = {
    {100, 1, 7, sw},
    {100, 4, 3, sw}
};

#define CAVE_ENEMIES 2
Enemy cave_enemies[CAVE_ENEMIES] = {
    {100, 3, 4, anl},
    {100, 3, 11, anl}
};

Enemy cur_enemy;
int seven_segment_counter = 10;
int hero_timer_hit = 0;


#define NUM_NOTES 6
char the_notes[NUM_NOTES] = {'A', 'B', 'C', 'D', 'E', 'F'};

int children_positions[4][2] = {
    {6, 2},  // Right
    {6, 3}, // Left
    {5, 2}, // Up
    {5, 3}   // Down
};

#endif