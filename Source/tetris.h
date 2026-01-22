#ifndef __TETRIS_H
#define __TETRIS_H

#include <stdint.h>

#define GRID_H 20
#define GRID_W 10
#define PIXEL_DIM 12
#define OFF_X 4
#define OFF_Y 0

#define STATUS_STOP 0
#define STATUS_RUN  1
#define STATUS_END  2

#define ID_HALF_CLEAR 9  
#define ID_SLOW_DOWN  10

extern volatile int system_status;
extern volatile int current_points;
extern volatile int record_score;

extern volatile int slow_down_timer;

void Game_Setup(void);
void Generate_Block(void);
void Piece_Shift(int delta_x, int delta_y, int delta_rot);
void Instant_Fall(void);

void Spawn_Powerup(void);
void Apply_Malus(void);
void Activate_Half_Clear(void);
void Activate_Slow_Down(void);

#endif