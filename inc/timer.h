#ifndef __TIMER_H__
#define __TIMER_H__

void Timer0_Init(void);
unsigned int Timer_GetMs(void);
bit Timer_IsLogicTick(void);
bit Timer_IsRenderTick(void);
void Timer_ClearLogicTick(void);
void Timer_ClearRenderTick(void);

#endif

