#ifndef INTERACT_H_INCLUDED
#define INTERACT_H_INCLUDED

#include <windows.h>
#include "dem.h" // Added for picking function signature

typedef struct {
    float cameraYaw;
    float cameraPitch;
    float cameraDistance;
    float cameraX;
    float cameraY;

    int wireframe;
    int showTerrain;
    int showLiDAR;
    int showContours;
    int showHillshade;
    int lighting;
    int reflection;
    int shadows;
    int fog;
    int elevationColor;
    float lidarPointSize;

    int leftMouseDown;
    int rightMouseDown;
    int lastMouseX;
    int lastMouseY;
} InteractionState;

void Interact_Initialize(void);
void Interact_HandleKey(WPARAM key);
void Interact_MouseDown(int button, int x, int y);
void Interact_MouseUp(int button);
void Interact_MouseMove(int x, int y);
void Interact_MouseWheel(short delta);
void Interact_ApplyCamera(void);
const InteractionState *Interact_GetState(void);

// NEW: Mouse picking function
int Interact_PickTerrain(int mouseX, int mouseY, const DEM *dem, float *outX, float *outY, float *outZ);

#endif // INTERACT_H_INCLUDED
