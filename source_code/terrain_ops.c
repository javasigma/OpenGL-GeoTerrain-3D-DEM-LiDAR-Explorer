
#include <math.h>
#include <stdlib.h>
#include "terrain_ops.h"

#define PI 3.14159265358979323846f

static float Clamp(float value, float minimum, float maximum)
{
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

/* Calculate elevation gradient using neighboring cells */
static void GetGradient(
    const DEM *dem, int x, int z,
    float *dx, float *dz)
{
    int left  = (x > 0) ? x - 1 : x;
    int right = (x < dem->width - 1) ? x + 1 : x;

    int back  = (z > 0) ? z - 1 : z;
    int front = (z < dem->height - 1) ? z + 1 : z;

    float distanceX = (right - left) * dem->spacing;
    float distanceZ = (front - back) * dem->spacing;

    *dx = 0.0f;
    *dz = 0.0f;

    if (distanceX > 0.0f)
        *dx = (DEM_GetElevation(dem, right, z) -
               DEM_GetElevation(dem, left, z)) / distanceX;

    if (distanceZ > 0.0f)
        *dz = (DEM_GetElevation(dem, x, front) -
               DEM_GetElevation(dem, x, back)) / distanceZ;
}

float TerrainOps_GetSlope(const DEM *dem, int x, int z)
{
    if (!dem || !dem->elevation ||
        x < 0 || x >= dem->width ||
        z < 0 || z >= dem->height)
        return 0.0f;

    float dx, dz;
    GetGradient(dem, x, z, &dx, &dz);

    float slope = atan2f(sqrtf(dx * dx + dz * dz), 1.0f);

    return slope * 180.0f / PI;
}

float TerrainOps_GetHillshade(
    const DEM *dem, int x, int z,
    float sunAzimuth, float sunAltitude)
{
    if (!dem || !dem->elevation ||
        x < 0 || x >= dem->width ||
        z < 0 || z >= dem->height)
        return 0.0f;

    float dx, dz;
    GetGradient(dem, x, z, &dx, &dz);

    float length = sqrtf(dx * dx + 1.0f + dz * dz);

    float nx = -dx / length;
    float ny = 1.0f / length;
    float nz = -dz / length;

    float azimuth = sunAzimuth * PI / 180.0f;
    float altitude = sunAltitude * PI / 180.0f;

    float lx = cosf(altitude) * sinf(azimuth);
    float ly = sinf(altitude);
    float lz = cosf(altitude) * cosf(azimuth);

    float intensity = nx * lx + ny * ly + nz * lz;

    return Clamp(intensity, 0.0f, 1.0f);
}

int TerrainOps_IsContour(
    const DEM *dem, int x, int z, float interval)
{
    if (!dem || !dem->elevation || interval <= 0.0f ||
        x < 0 || x >= dem->width ||
        z < 0 || z >= dem->height)
        return 0;

    float elevation = DEM_GetElevation(dem, x, z);
    float remainder = fmodf(fabsf(elevation), interval);

    float distance = fminf(remainder, interval - remainder);

    return distance < interval * 0.025f;
}

int TerrainOps_IsVisible(
    const DEM *dem,
    int x0, int z0, float observerHeight,
    int x1, int z1, float targetHeight)
{
    if (!dem || !dem->elevation)
        return 0;

    if (x0 < 0 || x0 >= dem->width ||
        x1 < 0 || x1 >= dem->width ||
        z0 < 0 || z0 >= dem->height ||
        z1 < 0 || z1 >= dem->height)
        return 0;

    int stepsX = abs(x1 - x0);
    int stepsZ = abs(z1 - z0);
    int steps = (stepsX > stepsZ) ? stepsX : stepsZ;

    if (steps <= 1)
        return 1;

    float startElevation =
        DEM_GetElevation(dem, x0, z0) + observerHeight;

    float endElevation =
        DEM_GetElevation(dem, x1, z1) + targetHeight;

    for (int i = 1; i < steps; i++)
    {
        float t = (float)i / steps;

        int x = (int)(x0 + (x1 - x0) * t + 0.5f);
        int z = (int)(z0 + (z1 - z0) * t + 0.5f);

        float terrainHeight = DEM_GetElevation(dem, x, z);

        float sightHeight =
            startElevation + (endElevation - startElevation) * t;

        if (terrainHeight >= sightHeight)
            return 0;
    }

    return 1;
}
