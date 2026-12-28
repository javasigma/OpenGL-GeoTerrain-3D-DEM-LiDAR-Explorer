#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "dem.h"

float DEM_GetElevation(const DEM *dem, int x, int z) {
    if (!dem || !dem->elevation) return 0.0f;
    if (x < 0) x = 0;
    if (x >= dem->width) x = dem->width - 1;
    if (z < 0) z = 0;
    if (z >= dem->height) z = dem->height - 1;
    return dem->elevation[z * dem->width + x];
}

int DEM_Generate(DEM *dem, int width, int height, float spacing) {
    if (!dem || width < 2 || height < 2) return 0;

    float *temp_elevation = (float*)malloc(width * height * sizeof(float));
    if (!temp_elevation) return 0;

    float maxH = -9999.0f, minH = 9999.0f;
    for (int z = 0; z < height; z++) {
        for (int x = 0; x < width; x++) {
            float nx = (float)x / (width - 1);
            float nz = (float)z / (height - 1);

            float h = 0.0f;
            h += sinf(nx * 3.0f * 3.14159f) * cosf(nz * 3.0f * 3.14159f) * 10.0f;
            h += sinf(nx * 7.0f * 3.14159f + 1.0f) * cosf(nz * 5.0f * 3.14159f) * 5.0f;
            h += sinf(nx * 15.0f * 3.14159f) * cosf(nz * 15.0f * 3.14159f) * 2.0f;

            float dist = sqrtf((nx - 0.5f)*(nx - 0.5f) + (nz - 0.5f)*(nz - 0.5f));
            h += (0.5f - dist) * 40.0f;
            if (h < 0.0f) h = 0.0f;

            temp_elevation[z * width + x] = h;
            if (h > maxH) maxH = h;
            if (h < minH) minH = h;
        }
    }

    // Only commit to struct if successful
    dem->width = width;
    dem->height = height;
    dem->spacing = spacing;
    dem->elevation = temp_elevation;
    dem->maxElevation = maxH;
    dem->minElevation = minH;
    return 1;
}

int DEM_LoadASCII(DEM *dem, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    int ncols = 0, nrows = 0;
    float xll = 0.0f, yll = 0.0f, cellsize = 1.0f, nodata = -9999.0f;

    // Robust parsing with return value checks
    if (fscanf(f, "ncols %d", &ncols) != 1) { fclose(f); return 0; }
    if (fscanf(f, "nrows %d", &nrows) != 1) { fclose(f); return 0; }
    if (fscanf(f, "xllcorner %f", &xll) != 1) { fclose(f); return 0; } // Float as suggested
    if (fscanf(f, "yllcorner %f", &yll) != 1) { fclose(f); return 0; }
    if (fscanf(f, "cellsize %f", &cellsize) != 1) { fclose(f); return 0; }
    if (fscanf(f, "NODATA_value %f", &nodata) != 1) {
        nodata = -9999.0f; // Safe default if missing
    }

    if (ncols <= 0 || nrows <= 0) {
        fclose(f);
        return 0;
    }

    // Allocate to temporary pointer first to prevent partial initialization on failure
    float *temp_elevation = (float*)malloc(ncols * nrows * sizeof(float));
    if (!temp_elevation) {
        fclose(f);
        return 0;
    }

    float maxH = -9999.0f, minH = 9999.0f;
    int validCount = 0;

    for (int z = nrows - 1; z >= 0; z--) {
        for (int x = 0; x < ncols; x++) {
            float val;
            if (fscanf(f, "%f", &val) == 1) {
                if (val == nodata) {
                    temp_elevation[z * ncols + x] = 0.0f; // Safe fallback
                } else {
                    temp_elevation[z * ncols + x] = val;
                    if (val > maxH) maxH = val;
                    if (val < minH) minH = val;
                    validCount++;
                }
            } else {
                temp_elevation[z * ncols + x] = 0.0f;
            }
        }
    }
    fclose(f);

    if (validCount == 0) {
        free(temp_elevation);
        return 0;
    }

    // Commit to struct only after full success
    dem->width = ncols;
    dem->height = nrows;
    dem->spacing = cellsize;
    dem->elevation = temp_elevation;
    dem->maxElevation = maxH;
    dem->minElevation = minH;

    return 1;
}

void DEM_Destroy(DEM *dem) {
    if (dem && dem->elevation) {
        free(dem->elevation);
        dem->elevation = NULL;
        dem->width = 0;
        dem->height = 0;
    }
}
