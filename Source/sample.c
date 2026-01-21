#include <stdio.h>
#include <stdlib.h> 
#include "LPC17xx.h"
#include "GLCD/GLCD.h"
#include "joystick/joystick.h"
#include "RIT/RIT.h"
#include "tetris.h"
#include "adc/adc.h"    
#include "timer/timer.h" 

// External flags that are in IRQ_RIT
extern volatile int req_start;
extern volatile int req_pause;
extern volatile int req_move_left;
extern volatile int req_move_right;
extern volatile int req_rotate;
extern volatile int req_hard_drop;
extern volatile int req_gravity_step;

int main (void) {
    int prev_status = -1;

    SystemInit();
    LCD_Initialization();
    LCD_Clear(Black);
    
    joystick_init();
	
		ADC_init();
    
    LPC_GPIO2->FIODIR &= ~(1 << 11);
    LPC_GPIO2->FIODIR &= ~(1 << 12);
		
		// RIT of 50ms for the number of CC in 1 ms with 100Mhz processor
    init_RIT(50 * 100000);			
    
    LPC_SC->PCON |= 0x1;
    LPC_SC->PCON &= ~(0x2);
		
		init_timer(0, 0);
    enable_timer(1);
    
    Game_Setup();
    enable_RIT();
		
		ADC_start_conversion();

    while (1) {
        // Start game 
        if (req_start) {
            req_start = 0;
            srand(LPC_TIM1->TC); // Now it uses TIM1 for seed cause TIM0 is for audio
            Game_Setup(); 
            Generate_Block();  
            system_status = STATUS_RUN;
            prev_status = STATUS_RUN;
            GUI_Text(140, 120, (uint8_t *)"      ", Black, Black); 
        }

        // Pause 
        if (req_pause) {
            req_pause = 0;
            if (system_status == STATUS_RUN) {
                system_status = STATUS_STOP;
            } else if (system_status == STATUS_STOP) {
                system_status = STATUS_RUN;
            }
        }

        // Update pause UI
        if (system_status != prev_status) {
            if (system_status == STATUS_STOP) {
                GUI_Text(140, 120, (uint8_t *)"PAUSED", Yellow, Black);
            } else if (system_status == STATUS_RUN) {
                GUI_Text(140, 120, (uint8_t *)"      ", Black, Black);
            }
            prev_status = system_status;
        }

        // Moves 
        if (system_status == STATUS_RUN) {
            
            if (req_move_left) {
                req_move_left = 0;
                Piece_Shift(-1, 0, 0);
            }

            if (req_move_right) {
                req_move_right = 0;
                Piece_Shift(1, 0, 0);
            }

            if (req_rotate) {
                req_rotate = 0;
                Piece_Shift(0, 0, 1);
            }

            if (req_hard_drop) {
                req_hard_drop = 0;
                Instant_Fall();
            }

            if (req_gravity_step) {
                req_gravity_step = 0;
                Piece_Shift(0, 1, 0); 
            }
        }
    }
}