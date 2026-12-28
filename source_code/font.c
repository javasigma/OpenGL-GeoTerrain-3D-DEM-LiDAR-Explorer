#include <windows.h>
#include <GL/gl.h>
#include <stdarg.h>
#include <stdio.h>
#include "font.h"

static GLuint fontBase = 0;

int BuildFont(HDC hDC) {
    HFONT font = CreateFontA(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
        FF_DONTCARE | DEFAULT_PITCH, "Consolas");
    if (!font) return 0;

    fontBase = glGenLists(256);
    if (fontBase == 0) { DeleteObject(font); return 0; }

    HFONT oldFont = (HFONT)SelectObject(hDC, font);
    BOOL result = wglUseFontBitmapsA(hDC, 0, 256, fontBase);
    SelectObject(hDC, oldFont);
    DeleteObject(font);

    if (!result) { glDeleteLists(fontBase, 256); fontBase = 0; return 0; }
    return 1;
}

void KillFont(void) {
    if (fontBase != 0) { glDeleteLists(fontBase, 256); fontBase = 0; }
}

void glPrint(const char *format, ...) {
    if (fontBase == 0 || !format) return;
    char text[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    glPushAttrib(GL_LIST_BIT);
    glListBase(fontBase);
    glCallLists((GLsizei)strlen(text), GL_UNSIGNED_BYTE, text);
    glPopAttrib();
}

void Font_DrawHUD(const DEM *dem, const InteractionState *state, float px, float py, float pz, int hasPick, int fps) {
    if (!dem || !state || fontBase == 0) return;

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    int width = viewport[2];
    int height = viewport[3];

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor4f(0.02f, 0.04f, 0.08f, 0.85f);
    glBegin(GL_QUADS);
        glVertex2i(10, height - 240); glVertex2i(380, height - 240);
        glVertex2i(380, height - 10); glVertex2i(10, height - 10);
    glEnd();

    glColor3f(0.3f, 0.85f, 1.0f);
    glRasterPos2i(22, height - 32);
    glPrint("GEOTERRAIN 3D - DEM & LIDAR EXPLORER");

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2i(22, height - 58);
    glPrint("FPS: %d | DEM: %d x %d", fps, dem->width, dem->height);

    glRasterPos2i(22, height - 80);
    glPrint("Elevation: %.2f - %.2f", dem->minElevation, dem->maxElevation);

    if (hasPick) {
        glColor3f(1.0f, 0.9f, 0.3f);
        glRasterPos2i(22, height - 102);
        glPrint("Picked: X=%.1f Y=%.1f Z=%.1f", px, py, pz);
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
        glRasterPos2i(22, height - 102);
        glPrint("Camera: X=%.1f Y=%.1f Dist=%.1f", state->cameraX, state->cameraY, state->cameraDistance);
    }

    glRasterPos2i(22, height - 124);
    glPrint("Layers: Terrain[%s] LiDAR[%s]", state->showTerrain ? "ON" : "OFF", state->showLiDAR ? "ON" : "OFF");

    glRasterPos2i(22, height - 146);
    glPrint("Contours[%s] Hillshade[%s]", state->showContours ? "ON" : "OFF", state->showHillshade ? "ON" : "OFF");

    glRasterPos2i(22, height - 168);
    glPrint("Effects: Light[%s] Reflect[%s] Shadow[%s]",
            state->lighting ? "ON" : "OFF", state->reflection ? "ON" : "OFF", state->shadows ? "ON" : "OFF");

    glColor3f(0.7f, 0.7f, 0.7f);
    glRasterPos2i(22, 25);
    glPrint("W:Wireframe 1-4:Layers L:Light F:Fog R:Reflect S:Shadow C:Color +/-:PointSize");
    glRasterPos2i(22, 8);
    glPrint("Double-Click terrain to pick coordinates | Left/Right Drag to Orbit/Pan | Wheel to Zoom");

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}
