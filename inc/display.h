#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "config.h"
#include "entity.h"

void Display_Init(void);
void Display_DrawStartPage(void);
void Display_DrawSelectPage(unsigned char difficulty);
void Display_DrawPausePage(void);
void Display_DrawResultPage(bit win, unsigned int score);
void Display_DrawGamePage(unsigned char cursor_row,
                          unsigned char cursor_col,
                          unsigned char plant_type[ROWS][COLS],
                          unsigned char plant_hp[ROWS][COLS],
                          Enemy *enemies,
                          Bullet *bullets,
                          unsigned int score,
                          unsigned int wave);

#endif

