#include "input.h"
#include "display.h"
#include "game.h"
#include "timer.h"

void main(void)
{
    KeyEvent key;

    Display_Init();
    Input_Init();
    Timer0_Init();
    Game_Init();

    while (1) {
        key = Input_ScanEvent();
        Game_Run(key);
    }
}

