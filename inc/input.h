#ifndef __INPUT_H__
#define __INPUT_H__

typedef enum {
    KEY_NONE = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_OK,
    KEY_BACK,
    KEY_PLANT_TANK,
    KEY_PLANT_SHOOT
} KeyEvent;

void Input_Init(void);
KeyEvent Input_ScanEvent(void);

#endif

