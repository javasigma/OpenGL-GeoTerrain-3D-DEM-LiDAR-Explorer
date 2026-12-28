
#ifndef TERRAIN_OPS_H_INCLUDED
#define TERRAIN_OPS_H_INCLUDED

#include "dem.h"

/* Terrain slope in degrees */
float TerrainOps_GetSlope(const DEM *dem, int x, int z);

/* Hillshade intensity between 0.0 and 1.0 */
float TerrainOps_GetHillshade(
    const DEM *dem,
    int x,
    int z,
    float sunAzimuth,
    float sunAltitude
);

/* Check whether a point lies near a contour level */
int TerrainOps_IsContour(
    const DEM *dem,
    int x,
    int z,
    float interval
);

/* Check visibility between two terrain grid positions */
int TerrainOps_IsVisible(
    const DEM *dem,
    int x0, int z0, float observerHeight,
    int x1, int z1, float targetHeight
);

#endif // TERRAIN_OPS_H_INCLUDED
