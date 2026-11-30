#ifndef KUPOS_SCREEN_H
#define KUPOS_SCREEN_H
#include "kupos_types.h"
void screen_initialize(void);
void screen_clear(void);
void screen_put_at(char c, u8 color, u32 x, u32 y);
void screen_scroll(void);
#endif
