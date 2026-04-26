#include "timer.h"

static unsigned int g_ms = 0;
static bit g_logic_tick = 0;
static bit g_render_tick = 0;

void Timer0_Init(void)
{
    /* TODO: 配 TMOD / TH0 / TL0 / ET0 / EA / TR0 */
}

unsigned int Timer_GetMs(void)
{
    return g_ms;
}

bit Timer_IsLogicTick(void)
{
    return g_logic_tick;
}

bit Timer_IsRenderTick(void)
{
    return g_render_tick;
}

void Timer_ClearLogicTick(void)
{
    g_logic_tick = 0;
}

void Timer_ClearRenderTick(void)
{
    g_render_tick = 0;
}

void timer0_isr(void) interrupt 1
{
    /* TODO: 重装初值 */
    g_ms++;
    /* TODO: 例如每100ms 置一次逻辑 tick */
    /* TODO: 例如每80ms 置一次渲染 tick */
}

