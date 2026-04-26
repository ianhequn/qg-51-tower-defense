#include "game.h"
#include "config.h"
#include "display.h"
#include "entity.h"
#include "timer.h"

static unsigned char page;
static unsigned char difficulty;
static unsigned char cursor_row;
static unsigned char cursor_col;
static unsigned char plant_type[ROWS][COLS];
static unsigned char plant_hp[ROWS][COLS];
static unsigned int score;
static unsigned int wave;
static bit game_win;
static bit game_over;

static void Map_Clear(void)
{
    unsigned char i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 6; j++) {
            plant_type[i][j] = 0;
            plant_hp[i][j] = 0;
        }
    }
    /* TODO: 清空地图和植物血量 */
}

static void Game_ResetRound(void)
{
    cursor_row = 0;
    cursor_col = 0;
    score = 0;
    wave = 1;
    game_win = 0;
    game_over = 0;
    Map_Clear();
    Entity_Init();
    /* TODO: 初始化页面进入游戏时的所有状态 */
}

static void StartPage_Handle(KeyEvent key)
{
    if (key == KEY_OK) {
        page = PAGE_SELECT;
    }
    /* TODO: 按确认进入选择页 */
}

static void SelectPage_Handle(KeyEvent key)
{
    if (key == KEY_LEFT) {
        if (difficulty > 1) {
            difficulty--;
        }
    }
    if (key == KEY_RIGHT) {
        if (difficulty < 3) {
            difficulty++;
        }
    }
    if (key == KEY_OK) {
        Game_ResetRound();
        page = PAGE_GAME;
    }
    if (key == KEY_BACK) {
        page = PAGE_START;
    }
    /* TODO: 选择难度并进入游戏 */
}

static void PausePage_Handle(KeyEvent key)
{
    key = key;
    /* TODO: 返回游戏或回到开始页 */
}

static void ResultPage_Handle(KeyEvent key)
{
    if (key == KEY_OK) {
        page = PAGE_START;
    }
    /* TODO: 返回开始页 */
}

static void Game_HandleInput(KeyEvent key)
{
    if (key == KEY_BACK) {
        page = PAGE_PAUSE;
    }

    if (key == KEY_RIGHT) {
        if (cursor_col < 5) {
            cursor_col++;
        }
    }
    if (key == KEY_LEFT) {
        if (cursor_col > 0) {
            cursor_col--;
        }
    }
    if (key == KEY_DOWN) {
        if (cursor_row < 2) {
            cursor_row++;
        }
    }
    if (key == KEY_UP) {
        if (cursor_row > 0) {
            cursor_row--;
        }
    }

    if (key == KEY_PLANT_SHOOT) {
        if (plant_type[cursor_row][cursor_col] != 1) {
            plant_type[cursor_row][cursor_col] = 1;
            plant_hp[cursor_row][cursor_col] = 3;
        }
    }

    if (key == KEY_PLANT_TANK) {
        if (plant_type[cursor_row][cursor_col] != 2) {
            plant_type[cursor_row][cursor_col] = 2;
            plant_hp[cursor_row][cursor_col] = 5;
        }
    }

    /* TODO: 光标移动、放墙、放射手、暂停 */
}

static void Game_SpawnLogic(void)
{
    /* TODO: 按波次/节拍生成敌人 */
}

static void Game_ShooterLogic(void)
{
    /* TODO: 射手是否发子弹 */
}

static void Game_CheckResult(void)
{
    /* TODO: 判失败/胜利，切到结果页 */
}

static void GamePage_Handle(KeyEvent key)
{
    Game_HandleInput(key);
    Display_DrawGamePage(cursor_row, cursor_col, plant_type, plant_hp,
                         Enemy_GetArray(), Bullet_GetArray(), score, wave);
}

void Game_Init(void)
{
    page = PAGE_START;
    difficulty = 1;
    cursor_row = 0;
    cursor_col = 0;
    score = 0;
    wave = 1;
    game_win = 0;
    game_over = 0;
    Map_Clear();
    Entity_Init();
}

void Game_Run(KeyEvent key)
{
    switch (page) {
        case PAGE_START:
            StartPage_Handle(key);
            Display_DrawStartPage();
            break;
        case PAGE_SELECT:
            SelectPage_Handle(key);
            Display_DrawSelectPage(difficulty);
            break;
        case PAGE_GAME:
            GamePage_Handle(key);
            break;
        case PAGE_PAUSE:
            PausePage_Handle(key);
            Display_DrawPausePage();
            break;
        case PAGE_RESULT:
            ResultPage_Handle(key);
            Display_DrawResultPage(game_win, score);
            break;
        default:
            page = PAGE_START;
            break;
    }
}

