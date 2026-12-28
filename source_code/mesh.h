
#ifndef MESH_H_INCLUDED
#define MESH_H_INCLUDED

#include "dem.h"
#include "lidar.h"

void DrawTerrain(const DEM *dem);

void DrawTerrainEx(
    const DEM *dem,
    int elevationColor,
    int hillshade
);

void DrawPointCloud(const LiDARCloud *cloud, float pointSize);

void DrawContours(const DEM *dem, float interval);

#endif // MESH_H_INCLUDED
