#include "LPC17xx.h"
#include "RIT.h"
#include "tetris.h"
#include "adc/adc.h"
#include "timer.h"

// Flags to use for the main
volatile int req_start = 0;
volatile int req_pause = 0;
volatile int req_move_left = 0;
volatile int req_move_right = 0;
volatile int req_rotate = 0;
volatile int req_hard_drop = 0;
volatile int req_gravity_step = 0;

// Music data
volatile int sfx_duration = 0;
int note_idx = 0;
int note_time = 0;
const int bg_music[] = {
    843, 8, 1125, 4, 1062, 4, 946, 8, 1062, 4, 1125, 4,
    1263, 8, 1263, 4, 1062, 4, 843, 8, 946, 4, 1062, 4,
    1125, 6, 1062, 2, 946, 8, 843, 8,
    1062, 8, 1263, 8, 1263, 8, 0, 4
};
const int music_len = 38;

void Play_Note(int freq) {
    if(freq > 0) {
        reset_timer(0);
        init_timer(0, freq);
        enable_timer(0);
    } else {
        disable_timer(0);
    }
}

void Play_Sound_Effect(int freq, int duration) {
    sfx_duration = duration;
    Play_Note(freq);
}

void RIT_IRQHandler (void)
{	
    LPC_RIT->RICTRL |= 0x1;
    
    static int button_key1 = 0; 
    static int button_key2 = 0;
    
    static int joystick_left = 0;
    static int joystick_right = 0;
    static int joystick_up = 0;
    
    static int gravity_tick = 0;
    //int speed_limit = 20;
	
		static int adc_div = 0;
	
		adc_div++;
    if(adc_div >= 10) {
        ADC_start_conversion();
        adc_div = 0;
    }
		
		// Audio logic
    if(system_status == STATUS_RUN) {
        if(sfx_duration > 0) {
            sfx_duration--;
        } else {
            // Background music
            if(note_time <= 0) {
                int f = bg_music[note_idx * 2];
                int d = bg_music[note_idx * 2 + 1];
                Play_Note(f);
                note_time = d;
                note_idx++;
                if(note_idx >= (music_len/2)) note_idx = 0;
            } else {
                note_time--;
            }
        }
    } else {
        disable_timer(0); // Mute if paused
    }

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
        // 0V=20 ticks, 3.3V=4 ticks
        int speed_limit = 20 - (AD_current * 16 / 4095);
			
        if(speed_limit < 4) 
					speed_limit = 4;
        
				// Slow down effect
				if(slow_down_timer > 0) {
            slow_down_timer--;
            if(speed_limit < 20) 
							speed_limit = 20;
        }
				
        // Pressing down now causes double speed
        if((LPC_GPIO1->FIOPIN & (1<<26)) == 0) {
            speed_limit = speed_limit / 2;
            if(speed_limit < 1) speed_limit = 1;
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