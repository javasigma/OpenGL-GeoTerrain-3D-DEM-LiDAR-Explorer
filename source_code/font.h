#ifndef FONT_H_INCLUDED
#define FONT_H_INCLUDED
#include <windows.h>
#include "dem.h"
#include "interact.h"

int BuildFont(HDC hDC);
void KillFont(void);
void glPrint(const char *format, ...);
void Font_DrawHUD(const DEM *dem, const InteractionState *state, float px, float py, float pz, int hasPick, int fps);
#endif // FONT_H_INCLUDED
