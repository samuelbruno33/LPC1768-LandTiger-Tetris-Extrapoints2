#include "LPC17xx.h"
#include "RIT.h"
#include "tetris.h"

// Flags to use for the main
volatile int req_start = 0;
volatile int req_pause = 0;
volatile int req_move_left = 0;
volatile int req_move_right = 0;
volatile int req_rotate = 0;
volatile int req_hard_drop = 0;
volatile int req_gravity_step = 0;

void RIT_IRQHandler (void)
{	
    LPC_RIT->RICTRL |= 0x1;
    
    static int button_key1 = 0; 
    static int button_key2 = 0;
    
    static int joystick_left = 0;
    static int joystick_right = 0;
    static int joystick_up = 0;
    
    static int gravity_tick = 0;
    int speed_limit = 20; 

    // Button KEY1
    if((LPC_GPIO2->FIOPIN & (1<<11)) == 0){ 
        button_key1++;
        if(button_key1 == 1) { 
            if(system_status == STATUS_END) {
                req_start = 1;
            } else {
                req_pause = 1;
            }
        }
    } else { 
        button_key1 = 0; 
    }		
    
    // Button KEY2
    if((LPC_GPIO2->FIOPIN & (1<<12)) == 0){
        button_key2++;
        if(button_key2 == 1) { 
            if(system_status == STATUS_RUN) {
                req_hard_drop = 1;
            }
        }
    } else {	
        button_key2 = 0;			
    }	
    
    // Joystick
    if(system_status == STATUS_RUN) {
        
        // Press down
        if((LPC_GPIO1->FIOPIN & (1<<26)) == 0) {
            speed_limit = 10; 
        } else {
            speed_limit = 20; 
        }
        
        // Gravity timer
        gravity_tick++;
        if(gravity_tick >= speed_limit) {
            req_gravity_step = 1;
            gravity_tick = 0;
        }

        // Press left
        if((LPC_GPIO1->FIOPIN & (1<<27)) == 0) { 
            joystick_left++;
            if(joystick_left == 1) req_move_left = 1; 
        } else joystick_left = 0;

        // Press right
        if((LPC_GPIO1->FIOPIN & (1<<28)) == 0) {
            joystick_right++;
            if(joystick_right == 1) req_move_right = 1;
        } else joystick_right = 0;

        // Press upp
        if((LPC_GPIO1->FIOPIN & (1<<29)) == 0) {
            joystick_up++;
            if(joystick_up == 1) req_rotate = 1;
        } else joystick_up = 0;
    }
}