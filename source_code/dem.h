#ifndef DEM_H_INCLUDED
#define DEM_H_INCLUDED

typedef struct {
    int width;
    int height;
    float spacing;
    float minElevation;
    float maxElevation;
    float *elevation;
} DEM;

int DEM_LoadASCII(DEM *dem, const char *filename);
int DEM_Generate(DEM *dem, int width, int height, float spacing);
void DEM_Destroy(DEM *dem);
float DEM_GetElevation(const DEM *dem, int x, int z);

#endif // DEM_H_INCLUDED
