#include <GL/gl.h>
#include <math.h>
#include "mesh.h"
#include "terrain_ops.h"

#define TERRAIN_SCALE 0.15f

static float TerrainX(const DEM *dem, int x) {
    return -(dem->width - 1) * dem->spacing * TERRAIN_SCALE * 0.5f + x * dem->spacing * TERRAIN_SCALE;
}

static float TerrainZ(const DEM *dem, int z) {
    return -(dem->height - 1) * dem->spacing * TERRAIN_SCALE * 0.5f + z * dem->spacing * TERRAIN_SCALE;
}

static void SetTerrainNormal(const DEM *dem, int x, int z) {
    float dx = 0.0f, dz = 0.0f;
    int left = (x > 0) ? x - 1 : x;
    int right = (x < dem->width - 1) ? x + 1 : x;
    int back = (z > 0) ? z - 1 : z;
    int front = (z < dem->height - 1) ? z + 1 : z;

    float distanceX = (right - left) * dem->spacing;
    float distanceZ = (front - back) * dem->spacing;

    if (distanceX > 0.0f) dx = (DEM_GetElevation(dem, right, z) - DEM_GetElevation(dem, left, z)) / distanceX;
    if (distanceZ > 0.0f) dz = (DEM_GetElevation(dem, x, front) - DEM_GetElevation(dem, x, back)) / distanceZ;

    float nx = -dx, ny = 1.0f, nz = -dz;
    float length = sqrtf(nx * nx + ny * ny + nz * nz);
    glNormal3f(nx / length, ny / length, nz / length);
}

void DrawTerrain(const DEM *dem) { DrawTerrainEx(dem, 0, 0); }

void DrawTerrainEx(const DEM *dem, int elevationColor, int hillshade) {
    if (!dem || !dem->elevation) return;

    for (int z = 0; z < dem->height - 1; z++) {
        glBegin(GL_TRIANGLE_STRIP);
        for (int x = 0; x < dem->width; x++) {
            for (int row = 0; row < 2; row++) {
                int currentZ = z + row;
                float h = DEM_GetElevation(dem, x, currentZ);
                float brightness = 1.0f;

                if (hillshade) {
                    brightness = TerrainOps_GetHillshade(dem, x, currentZ, 315.0f, 45.0f);
                    brightness = 0.25f + brightness * 0.75f;
                }

                if (elevationColor) {
                    float range = dem->maxElevation - dem->minElevation;
                    float t = range > 0.0f ? (h - dem->minElevation) / range : 0.0f;
                    if (t < 0.25f) glColor3f(0.10f * brightness, (0.35f + t) * brightness, 0.12f * brightness);
                    else if (t < 0.50f) glColor3f((0.25f + t) * brightness, 0.65f * brightness, 0.15f * brightness);
                    else if (t < 0.75f) glColor3f(0.65f * brightness, (0.55f - t * 0.2f) * brightness, 0.25f * brightness);
                    else glColor3f(0.85f * brightness, 0.85f * brightness, 0.85f * brightness);
                } else {
                    // FIX: Force white so GL_MODULATE doesn't darken the procedural texture
                    glColor3f(1.0f, 1.0f, 1.0f);
                }

                SetTerrainNormal(dem, x, currentZ);
                glTexCoord2f((float)x / (dem->width - 1), (float)currentZ / (dem->height - 1));
                glVertex3f(TerrainX(dem, x), h * TERRAIN_SCALE, TerrainZ(dem, currentZ));
            }
        }
        glEnd();
    }
}

void DrawPointCloud(const LiDARCloud *cloud, float pointSize) {
    if (!cloud || !cloud->points) return;
    glPointSize(pointSize);
    glBegin(GL_POINTS);
    for (int i = 0; i < cloud->count; i++) {
        const LiDARPoint *point = &cloud->points[i];
        float r = 0.9f, g = 0.3f, b = 0.1f; // Default (Building/Other)

        if (point->classification == LIDAR_GROUND) { r = 0.2f; g = 0.9f; b = 0.2f; }
        else if (point->classification == LIDAR_VEGETATION) { r = 0.1f; g = 0.8f; b = 0.1f; }

        // FIX: Multiply classification color by intensity instead of overwriting it
        float intensity = point->intensity;
        if (intensity > 1.0f) intensity = 1.0f;
        if (intensity < 0.3f) intensity = 0.3f;

        glColor3f(r * intensity, g * intensity, b * intensity);
        glVertex3f(point->x, point->y, point->z);
    }
    glEnd();
}

static int GetContourIntersection(float x1, float y1, float z1, float x2, float y2, float z2, float level, float *outX, float *outZ) {
    if ((y1 < level && y2 >= level) || (y2 < level && y1 >= level)) {
        float t = (level - y1) / (y2 - y1);
        *outX = x1 + t * (x2 - x1);
        *outZ = z1 + t * (z2 - z1);
        return 1;
    }
    return 0;
}

void DrawContours(const DEM *dem, float interval) {
    if (!dem || !dem->elevation || interval <= 0.0f) return;

    // FIX: Prevent z-fighting with terrain surface
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    float firstLevel = ceilf(dem->minElevation / interval) * interval;
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(1.5f);

    for (float level = firstLevel; level <= dem->maxElevation; level += interval) {
        glBegin(GL_LINES);
        for (int z = 0; z < dem->height - 1; z++) {
            for (int x = 0; x < dem->width - 1; x++) {
                float h[4];
                h[0] = DEM_GetElevation(dem, x, z);
                h[1] = DEM_GetElevation(dem, x + 1, z);
                h[2] = DEM_GetElevation(dem, x + 1, z + 1);
                h[3] = DEM_GetElevation(dem, x, z + 1);

                float px[4] = { TerrainX(dem, x), TerrainX(dem, x + 1), TerrainX(dem, x + 1), TerrainX(dem, x) };
                float pz[4] = { TerrainZ(dem, z), TerrainZ(dem, z), TerrainZ(dem, z + 1), TerrainZ(dem, z + 1) };

                float intersectionsX[4], intersectionsZ[4];
                int count = 0;

                for (int edge = 0; edge < 4; edge++) {
                    int next = (edge + 1) % 4;
                    float ix, iz;
                    if (GetContourIntersection(px[edge], h[edge], pz[edge], px[next], h[next], pz[next], level, &ix, &iz)) {
                        intersectionsX[count] = ix;
                        intersectionsZ[count] = iz;
                        count++;
                    }
                }

                for (int i = 0; i + 1 < count; i += 2) {
                    float y = level * TERRAIN_SCALE + 0.015f;
                    glVertex3f(intersectionsX[i], y, intersectionsZ[i]);
                    glVertex3f(intersectionsX[i + 1], y, intersectionsZ[i + 1]);
                }
            }
        }
        glEnd();
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
    glLineWidth(1.0f);
}
