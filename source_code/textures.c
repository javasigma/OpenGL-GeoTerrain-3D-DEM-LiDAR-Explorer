#include <windows.h>
#include <GL/gl.h>
#include <stdlib.h>
#include "textures.h"

static GLuint terrainTexture = 0;

void Textures_GetElevationColor(float elevation, float minElevation, float maxElevation, float *red, float *green, float *blue) {
    float range = maxElevation - minElevation;
    if (range <= 0.0f) range = 1.0f;
    float t = (elevation - minElevation) / range;

    if (t < 0.25f) { *red = 0.10f; *green = 0.30f + t; *blue = 0.12f; }
    else if (t < 0.50f) { *red = 0.20f + t; *green = 0.60f; *blue = 0.15f; }
    else if (t < 0.75f) { *red = 0.65f; *green = 0.50f; *blue = 0.25f; }
    else { *red = 0.85f; *green = 0.85f; *blue = 0.85f; }
}

int Textures_CreateDEMTexture(const DEM *dem) {
    if (!dem || !dem->elevation || dem->width < 2 || dem->height < 2) return 0;

    int pixelCount = dem->width * dem->height;
    GLubyte *pixels = (GLubyte*)malloc(pixelCount * 3 * sizeof(GLubyte));
    if (!pixels) return 0;

    for (int z = 0; z < dem->height; z++) {
        for (int x = 0; x < dem->width; x++) {
            int index = (z * dem->width + x) * 3;
            float elevation = DEM_GetElevation(dem, x, z);
            float r, g, b;
            Textures_GetElevationColor(elevation, dem->minElevation, dem->maxElevation, &r, &g, &b);
            pixels[index]     = (GLubyte)(r * 255.0f);
            pixels[index + 1] = (GLubyte)(g * 255.0f);
            pixels[index + 2] = (GLubyte)(b * 255.0f);
        }
    }

    if (terrainTexture == 0) glGenTextures(1, &terrainTexture);
    glBindTexture(GL_TEXTURE_2D, terrainTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, dem->width, dem->height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
    glBindTexture(GL_TEXTURE_2D, 0);
    free(pixels);
    return terrainTexture != 0;
}

void Textures_Enable(void) {
    if (terrainTexture != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, terrainTexture);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }
}

void Textures_Disable(void) {
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void Textures_Destroy(void) {
    if (terrainTexture != 0) {
        glDeleteTextures(1, &terrainTexture);
        terrainTexture = 0;
    }
}
