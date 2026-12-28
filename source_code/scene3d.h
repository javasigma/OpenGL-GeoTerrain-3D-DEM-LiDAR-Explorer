#ifndef SCENE3D_H_INCLUDED
#define SCENE3D_H_INCLUDED

#include "dem.h"

int InitializeScene(void);
void DrawGLScene(void);
void ShutdownScene(void);

// NEW: Expose the DEM to main.c for the HUD and picking
const DEM* Scene3D_GetDEM(void);

#endif // SCENE3D_H_INCLUDED
