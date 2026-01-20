#include "LPC17xx.h"
#include "timer.h"
#include "led.h"

/******************************************************************************
** Function name:		TIMER0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
** Used only for system heartbeat (LEDs). 
** Tetris logic is NOT here anymore.
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER0_IRQHandler (void)
{
    LPC_TIM0->IR = 1;			/* clear interrupt flag */
}


/******************************************************************************
** Function name:		TIMER1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}

/******************************************************************************
** End Of File
******************************************************************************/