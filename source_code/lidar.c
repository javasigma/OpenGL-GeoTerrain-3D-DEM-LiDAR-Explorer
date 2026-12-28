#include <stdlib.h>
#include <math.h>
#include "lidar.h"

#define TERRAIN_SCALE 0.15f

static float RandomFloat(float minimum, float maximum) {
    return minimum + ((float)rand() / (float)RAND_MAX) * (maximum - minimum);
}

static int RandomInt(int minimum, int maximum) {
    return minimum + rand() % (maximum - minimum + 1);
}

int LiDAR_Generate(LiDARCloud *cloud, const DEM *dem, int pointCount) {
    if (!cloud || !dem || !dem->elevation || pointCount <= 0 || dem->width < 2 || dem->height < 2)
        return 0;

    // FIX E: Initialize before generation to prevent stale pointers
    cloud->points = NULL;
    cloud->count = 0;

    cloud->points = (LiDARPoint*)malloc(pointCount * sizeof(LiDARPoint));
    if (!cloud->points) return 0;

    cloud->count = pointCount;

    float terrainWidth = (dem->width - 1) * dem->spacing * TERRAIN_SCALE;
    float terrainDepth = (dem->height - 1) * dem->spacing * TERRAIN_SCALE;
    float offsetX = -terrainWidth * 0.5f;
    float offsetZ = -terrainDepth * 0.5f;

    for (int i = 0; i < pointCount; i++) {
        LiDARPoint *point = &cloud->points[i];
        float gx = RandomFloat(0.0f, (float)(dem->width - 1));
        float gz = RandomFloat(0.0f, (float)(dem->height - 1));

        int ix = (int)gx;
        int iz = (int)gz;
        if (ix >= dem->width - 1) ix = dem->width - 2;
        if (iz >= dem->height - 1) iz = dem->height - 2;

        float fx = gx - ix;
        float fz = gz - iz;

        float h00 = DEM_GetElevation(dem, ix, iz);
        float h10 = DEM_GetElevation(dem, ix + 1, iz);
        float h01 = DEM_GetElevation(dem, ix, iz + 1);
        float h11 = DEM_GetElevation(dem, ix + 1, iz + 1);

        float ground = h00 * (1.0f - fx) * (1.0f - fz) +
                       h10 * fx * (1.0f - fz) +
                       h01 * (1.0f - fx) * fz +
                       h11 * fx * fz;

        point->x = offsetX + gx * dem->spacing * TERRAIN_SCALE;
        point->z = offsetZ + gz * dem->spacing * TERRAIN_SCALE;

        int randClass = RandomInt(0, 99);
        if (randClass < 65) {
            point->classification = LIDAR_GROUND;
            point->y = ground * TERRAIN_SCALE;
        } else if (randClass < 90) {
            point->classification = LIDAR_VEGETATION;
            point->y = (ground + RandomFloat(1.0f, 5.0f)) * TERRAIN_SCALE;
        } else {
            point->classification = LIDAR_BUILDING;
            point->y = (ground + RandomFloat(4.0f, 9.0f)) * TERRAIN_SCALE;
        }
        point->intensity = RandomFloat(0.3f, 1.0f);
    }
    return 1;
}

void LiDAR_Destroy(LiDARCloud *cloud) {
    if (cloud && cloud->points) {
        free(cloud->points);
        cloud->points = NULL;
        cloud->count = 0;
    }
}
