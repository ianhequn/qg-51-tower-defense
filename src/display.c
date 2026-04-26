#include "display.h"
#include <reg52.h>

#define LCD_DATA P0   /* 数据口，8位并口 */

sbit RS  = P2^6; /* RS=0 写命令，RS=1 写数据 */
sbit RW  = P2^5; /* RW=0 写 */
sbit EN  = P2^7; /* EN 使能脉冲 */
sbit RES = P2^0;
sbit PSB = P2^2;

void delay(unsigned int t)
{
    while (t--) {
    }
}

void lcdwritecmd(unsigned char cmd)
{
    RS = 0;
    RW = 0;
    EN = 0;
    LCD_DATA = cmd;
    EN = 1;
    delay(50);
    EN = 0;
    delay(200);
}

void lcdwritedata(unsigned char dat)
{
    RS = 1;
    RW = 0;
    EN = 0;
    LCD_DATA = dat;
    EN = 1;
    delay(50);
    EN = 0;
    delay(200);
}

void Display_Init(void)
{
    delay(50000); /* 上电后先等稳定 */
    PSB = 1;
    RES = 0;
    delay(1000);
    RES = 1;
    lcdwritecmd(0x30);
    delay(1000);
    lcdwritecmd(0x0C);
    lcdwritecmd(0x01);
    delay(1000);
    lcdwritecmd(0x06);
    /* TODO: 初始化 LCD12864/OLED */
}

void dingwei(unsigned char row, unsigned char col)
{
    unsigned char address;
    switch (row) {
        case 0: address = 0x80 + col; break;
        case 1: address = 0x90 + col; break;
        case 2: address = 0x88 + col; break;
        case 3: address = 0x98 + col; break;
        default: return;
    }
    lcdwritecmd(address);
}

void showstring(unsigned char row, unsigned char col, char *str)
{
    dingwei(row, col);
    while (*str != '\0') {
        lcdwritedata(*str);
        str++;
    }
}

void Display_DrawStartPage(void)
{
    lcdwritecmd(0x01);
    delay(100);
    showstring(0, 0, "qg towing game");
    showstring(1, 0, "press ok");
    /* TODO: 游戏名 + 开始提示 */
}

void Display_DrawSelectPage(unsigned char difficulty)
{
    lcdwritecmd(0x01);
    delay(100);
    showstring(0, 0, "select difficulty");
    difficulty = difficulty;
    /* TODO: 难度选择界面 */
}

void Display_DrawPausePage(void)
{
    lcdwritecmd(0x01);
    delay(100);
    showstring(0, 0, "pausing");
    showstring(1, 0, " press back ");
    /* TODO: 暂停提示 */
}

void Display_DrawResultPage(bit win, unsigned int score)
{
    lcdwritecmd(0x01);
    if (win == 1) {
        showstring(0, 0, "win");
    }
    if (win == 0) {
        showstring(0, 0, "lose");
    }
    score = score;
    /* TODO: 胜负 + 分数 */
}

void Display_DrawGamePage(unsigned char cursor_row,
                          unsigned char cursor_col,
                          unsigned char plant_type[ROWS][COLS],
                          unsigned char plant_hp[ROWS][COLS],
                          Enemy *enemies,
                          Bullet *bullets,
                          unsigned int score,
                          unsigned int wave)
{
    char rowbuf[ROWS][COLS + 1];
    int i, j;

    showstring(0, 0, "wave1");
    showstring(1, 0, "........");
    showstring(2, 0, "........");
    showstring(3, 0, "........");

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            rowbuf[i][j] = '.';
        }
        rowbuf[i][COLS] = '\0';
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 6; j++) {
            if (plant_type[i][j] == 1) {
                rowbuf[i][j] = 'S';
            }
            if (plant_type[i][j] == 2) {
                rowbuf[i][j] = 'T';
            }
        }
    }

    rowbuf[cursor_row][cursor_col] = '@';
    lcdwritecmd(0x01);
    delay(1000);
    showstring(1, 0, rowbuf[0]);
    showstring(2, 0, rowbuf[1]);
    showstring(3, 0, rowbuf[2]);
    plant_hp = plant_hp;
    enemies = enemies;
    bullets = bullets;
    score = score;
    wave = wave;
    /* TODO: 画网格、植物、敌人、子弹、光标、状态栏 */
}

