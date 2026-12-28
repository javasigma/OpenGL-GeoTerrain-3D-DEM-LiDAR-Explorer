#ifndef LIDAR_H_INCLUDED
#define LIDAR_H_INCLUDED
#include "dem.h"

#define LIDAR_GROUND 0
#define LIDAR_VEGETATION 1
#define LIDAR_BUILDING 2

typedef struct {
    float x, y, z;
    float intensity;
    int classification;
} LiDARPoint;

typedef struct {
    LiDARPoint *points;
    int count;
} LiDARCloud;

int LiDAR_Generate(LiDARCloud *cloud, const DEM *dem, int pointCount);
void LiDAR_Destroy(LiDARCloud *cloud);
#endif // LIDAR_H_INCLUDED
