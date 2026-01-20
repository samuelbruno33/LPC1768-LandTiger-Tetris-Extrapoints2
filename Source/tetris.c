#include "tetris.h"
#include "GLCD.h"
#include <stdio.h>
#include <stdlib.h>


volatile uint8_t grid_dim[GRID_H][GRID_W];
volatile int active_id = 0;
volatile int active_rot = 0;
volatile int pos_x = 3;
volatile int pos_y = 0;
volatile int current_points = 0;
volatile int record_score = 0;
volatile int removed_lines = 0;
volatile int system_status = STATUS_END; // Default state

const uint16_t BlockColors[7] = {Cyan, Blue, Red, Yellow, Green, Magenta, Red}; 

const uint8_t ShapeBlock[7][4][4][4] = {
    // I Shape
    {{{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}}, {{0,0,1,0}, {0,0,1,0}, {0,0,1,0}, {0,0,1,0}}, {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}}, {{0,0,1,0}, {0,0,1,0}, {0,0,1,0}, {0,0,1,0}}},
    // J Shape
    {{{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,1,0}, {0,1,0,0}, {0,1,0,0}, {0,0,0,0}}, {{0,0,0,0}, {1,1,1,0}, {0,0,1,0}, {0,0,0,0}}, {{0,1,0,0}, {0,1,0,0}, {1,1,0,0}, {0,0,0,0}}},
    // L Shape
    {{{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,0,0}, {0,1,0,0}, {0,1,1,0}, {0,0,0,0}}, {{0,0,0,0}, {1,1,1,0}, {1,0,0,0}, {0,0,0,0}}, {{1,1,0,0}, {0,1,0,0}, {0,1,0,0}, {0,0,0,0}}},
    // O Shape
    {{{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}},
    // S Shape
    {{{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,0,0}, {0,1,1,0}, {0,0,1,0}, {0,0,0,0}}, {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}}, {{1,0,0,0}, {1,1,0,0}, {0,1,0,0}, {0,0,0,0}}},
    // T Shape
    {{{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,1,0,0}, {0,1,1,0}, {0,1,0,0}, {0,0,0,0}}, {{0,0,0,0}, {1,1,1,0}, {0,1,0,0}, {0,0,0,0}}, {{0,1,0,0}, {1,1,0,0}, {0,1,0,0}, {0,0,0,0}}},
    // Z Shape
    {{{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}, {{0,0,1,0}, {0,1,1,0}, {0,1,0,0}, {0,0,0,0}}, {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}}, {{0,1,0,0}, {1,1,0,0}, {1,0,0,0}, {0,0,0,0}}}
};

void Paint_Pixel_Block(int r, int c, uint16_t color_val) {
    int i, j;
    int px_start = OFF_X + (c * PIXEL_DIM);
    int py_start = OFF_Y + (r * PIXEL_DIM);
    
    for(i = 0; i < PIXEL_DIM; i++) {
        for(j = 0; j < PIXEL_DIM; j++) {
            // Draw border or fill
            if (i == 0 || i == PIXEL_DIM-1 || j == 0 || j == PIXEL_DIM-1) {
                LCD_SetPoint(px_start + j, py_start + i, Black); 
            } else {
                LCD_SetPoint(px_start + j, py_start + i, color_val);
            }
        }
    }
}

void Render_Shape(int tx, int ty, int tid, int trot, uint16_t tcolor) {
    int r, c;
    for(r = 0; r < 4; r++) {
        for(c = 0; c < 4; c++) {
            if(ShapeBlock[tid][trot][r][c] == 1) {
                if (ty + r >= 0 && ty + r < GRID_H && tx + c >= 0 && tx + c < GRID_W) {
                     Paint_Pixel_Block(ty + r, tx + c, tcolor);
                }
            }
        }
    }
}

void Refresh_UI(void) {
    char buffer[12];
    sprintf(buffer, "%d", current_points);
    GUI_Text(140, 100, (uint8_t *)buffer, White, Black);
    sprintf(buffer, "%d", removed_lines);
    GUI_Text(140, 160, (uint8_t *)buffer, White, Black);
    sprintf(buffer, "%d", record_score);
    GUI_Text(140, 40, (uint8_t *)buffer, White, Black);
}

void Refresh_Grid(void) {
    int i, j;
    for(i = 0; i < GRID_H; i++) {
        for(j = 0; j < GRID_W; j++) {
            if(grid_dim[i][j] != 0) 
							Paint_Pixel_Block(i, j, BlockColors[grid_dim[i][j] - 1]);
            else 
							Paint_Pixel_Block(i, j, Black);
        }
    }
}
 
void Check_Lines(void) {
    int i, j, k;
    int count = 0;
    
    for(i = GRID_H - 1; i >= 0; i--) {
        int is_full = 1;
        for(j = 0; j < GRID_W; j++) {
            if(grid_dim[i][j] == 0) { 
							is_full = 0; 
							break; 
						}
        }
        if(is_full) {
            count++;
            for(k = i; k > 0; k--) {
                for(j = 0; j < GRID_W; j++) {
									grid_dim[k][j] = grid_dim[k-1][j];
								}
            }
            for(j = 0; j < GRID_W; j++) {
							grid_dim[0][j] = 0;
						}
            i++; 
        }
    }
    
    if (count > 0) {
        removed_lines += count;
        current_points += (100 * count);
			
        if(count == 4) 
					current_points += 200; // Bonus
				
        Refresh_Grid(); 
        Refresh_UI();
    }
}

int Validate_Pos(int check_x, int check_y, int check_rot) {
    int r, c;
    for(r = 0; r < 4; r++) {
        for(c = 0; c < 4; c++) {
            if(ShapeBlock[active_id][check_rot][r][c] == 1) {
                int abs_x = check_x + c;
                int abs_y = check_y + r;
							
                if (abs_x < 0 || abs_x >= GRID_W) 
									return 1;
								
                if (abs_y >= GRID_H) 
									return 1;
								
                if (abs_y >= 0 && grid_dim[abs_y][abs_x] != 0) 
									return 1;
            }
        }
    }
    return 0;
}


void Generate_Block(void) {
    static int upcoming = -1;
	
    if(upcoming == -1) 
			upcoming = rand() % 7; 
    
    active_id = upcoming;
    upcoming = rand() % 7;
    active_rot = 0;
    pos_x = 3; 
    pos_y = 0; 
    
    if (Validate_Pos(pos_x, pos_y, active_rot)) {
        system_status = STATUS_END;
        if (current_points > record_score) 
					record_score = current_points;
        Refresh_UI();
        GUI_Text(140, 120, (uint8_t *)"GAME OVER", Red, Black);
    } else {
        Render_Shape(pos_x, pos_y, active_id, active_rot, BlockColors[active_id]);
    }
}

void Secure_Piece(void) {
    int r, c;
    current_points += 10;
    for(r = 0; r < 4; r++) {
        for(c = 0; c < 4; c++) {
            if(ShapeBlock[active_id][active_rot][r][c] == 1) {
                if ((pos_y + r) < GRID_H) {
                    grid_dim[pos_y + r][pos_x + c] = active_id + 1; 
                }
            }
        }
    }
    Check_Lines(); 
    Refresh_UI();          
    Generate_Block();
}

void Piece_Shift(int dx, int dy, int drot) {
    int nx = pos_x + dx;
    int ny = pos_y + dy;
    int nrot = (active_rot + drot) % 4;
	
    if (nrot < 0) 
			nrot = 3;
    
    Render_Shape(pos_x, pos_y, active_id, active_rot, Black); // Clear
    
    if (Validate_Pos(nx, ny, nrot)) {
        Render_Shape(pos_x, pos_y, active_id, active_rot, BlockColors[active_id]); // Restore
        if (dy > 0) 
					Secure_Piece(); // Lock if vertical move failed
    } else {
        pos_x = nx;
        pos_y = ny;
        active_rot = nrot;
        Render_Shape(pos_x, pos_y, active_id, active_rot, BlockColors[active_id]); // Draw new
    }
}

void Instant_Fall(void) {
    Render_Shape(pos_x, pos_y, active_id, active_rot, Black);
    while(!Validate_Pos(pos_x, pos_y + 1, active_rot)) {
        pos_y++;
    }
    Render_Shape(pos_x, pos_y, active_id, active_rot, BlockColors[active_id]);
    Secure_Piece();
}

void Game_Setup(void) {
    int i, j;
    for(i = 0; i < GRID_H; i++) for(j = 0; j < GRID_W; j++) grid_dim[i][j] = 0;
    current_points = 0;
    removed_lines = 0;
    
    LCD_Clear(Black);
    LCD_DrawLine(4, 0, 4, 240, White);
    LCD_DrawLine(125, 0, 125, 240, White);
    GUI_Text(140, 20, (uint8_t *) "TOP", White, Black);
    GUI_Text(140, 80, (uint8_t *) "SCORE", White, Black);
    GUI_Text(140, 140, (uint8_t *) "LINES", White, Black);
    GUI_Text(140, 200, (uint8_t *) "Press KEY1", Green, Black);
    Refresh_UI();
}