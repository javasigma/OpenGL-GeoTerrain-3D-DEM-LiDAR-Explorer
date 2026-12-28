#ifndef TEXTURES_H_INCLUDED
#define TEXTURES_H_INCLUDED
#include "dem.h"

int Textures_CreateDEMTexture(const DEM *dem);
void Textures_Enable(void);
void Textures_Disable(void);
void Textures_Destroy(void);
void Textures_GetElevationColor(float elevation, float minElevation, float maxElevation, float *red, float *green, float *blue);
#endif // TEXTURES_H_INCLUDED
