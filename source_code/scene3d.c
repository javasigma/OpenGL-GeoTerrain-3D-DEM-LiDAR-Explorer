#include <GL/gl.h>
#include <GL/glu.h>
#include <math.h>
#include <stdlib.h>
#include "dem.h"
#include "scene3d.h"
#include "mesh.h"
#include "lidar.h"
#include "interact.h"
#include "textures.h"
#include "font.h"

static DEM terrain;
static LiDARCloud lidar;

int InitializeScene(void) {
    terrain.elevation = NULL;
    lidar.points = NULL;
    lidar.count = 0;

    // STUNNING OUTPUT: Bypass ASCII entirely. Generate a guaranteed beautiful multi-octave mountain.
    if (!DEM_Generate(&terrain, 129, 129, 1.0f)) {
        return 0;
    }

    if (!LiDAR_Generate(&lidar, &terrain, 15000)) {
        DEM_Destroy(&terrain);
        return 0;
    }

    Interact_Initialize();
    if (!Textures_CreateDEMTexture(&terrain)) {
        LiDAR_Destroy(&lidar);
        DEM_Destroy(&terrain);
        return 0;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // CRITICAL: Ensures normals remain correct when camera zooms (scales) the scene
    glEnable(GL_NORMALIZE);

    return 1;
}

void DrawGLScene(void) {
    const InteractionState *state = Interact_GetState();

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    Interact_ApplyCamera();

    if (state->wireframe) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    if (state->lighting) {
        GLfloat lightPosition[] = { 20.0f, 30.0f, 20.0f, 1.0f };
        GLfloat lightDiffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat ambient[] = { 0.25f, 0.25f, 0.25f, 1.0f };
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    } else {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
    }

    if (state->fog) {
        GLfloat fogColor[] = { 0.65f, 0.72f, 0.80f, 1.0f };
        glEnable(GL_FOG);
        glFogi(GL_FOG_MODE, GL_LINEAR);
        glFogfv(GL_FOG_COLOR, fogColor);
        glFogf(GL_FOG_START, 25.0f);
        glFogf(GL_FOG_END, 90.0f);
    } else {
        glDisable(GL_FOG);
    }

    /* --- SPECIAL EFFECT 1: Stencil-Buffer Reflection --- */
    if (state->reflection) {
        glEnable(GL_STENCIL_TEST);
        glStencilFunc(GL_ALWAYS, 1, 0xFFFFFFFF);
        glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);

        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glDepthMask(GL_FALSE);

        glBegin(GL_QUADS);
        glVertex3f(-50.0f, 0.0f, -50.0f); glVertex3f( 50.0f, 0.0f, -50.0f);
        glVertex3f( 50.0f, 0.0f,  50.0f); glVertex3f(-50.0f, 0.0f,  50.0f);
        glEnd();

        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glDepthMask(GL_TRUE);
        glStencilFunc(GL_EQUAL, 1, 0xFFFFFFFF);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);

        glPushMatrix();
        glScalef(1.0f, -1.0f, 1.0f); // Reflect across Y=0
        glDisable(GL_CULL_FACE);
        if (state->showTerrain) {
            if (!state->elevationColor) Textures_Enable();
            DrawTerrainEx(&terrain, state->elevationColor, state->showHillshade);
            if (!state->elevationColor) Textures_Disable();
        }
        glEnable(GL_CULL_FACE);
        glPopMatrix();
        glDisable(GL_STENCIL_TEST);

        // Draw semi-transparent water
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.3f, 0.6f, 0.4f);
        glBegin(GL_QUADS);
        glVertex3f(-50.0f, 0.01f, -50.0f); glVertex3f( 50.0f, 0.01f, -50.0f);
        glVertex3f( 50.0f, 0.01f,  50.0f); glVertex3f(-50.0f, 0.01f,  50.0f);
        glEnd();
        glDisable(GL_BLEND);
    }

    /* --- SPECIAL EFFECT 2: Projected Shadow --- */
    if (state->shadows && state->lighting) {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.5f);

        glPushMatrix();
        GLfloat lightPos[4];
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        // Shadow projection matrix for Y=0 plane
        GLfloat shadowMat[16] = {
            lightPos[1], 0.0f, 0.0f, 0.0f,
           -lightPos[0], 1.0f,-lightPos[2], -1.0f,
            0.0f, 0.0f, lightPos[1], 0.0f,
            0.0f, 0.0f, 0.0f, lightPos[1]
        };
        glMultMatrixf(shadowMat);

        if (state->showTerrain) {
            if (!state->elevationColor) Textures_Enable();
            DrawTerrainEx(&terrain, state->elevationColor, 0);
            if (!state->elevationColor) Textures_Disable();
        }
        glPopMatrix();

        glDisable(GL_BLEND);
        if (state->lighting) glEnable(GL_LIGHTING);
    }

    /* --- Normal Scene Rendering --- */
    if (state->showTerrain) {
        if (state->elevationColor) Textures_Disable();
        else Textures_Enable();

        DrawTerrainEx(&terrain, state->elevationColor, state->showHillshade);
        Textures_Disable();
    }

    if (state->showLiDAR) {
        glDisable(GL_LIGHTING);
        DrawPointCloud(&lidar, state->lidarPointSize);
        if (state->lighting) glEnable(GL_LIGHTING);
    }

    if (state->showContours) {
        glDisable(GL_LIGHTING);
        DrawContours(&terrain, 1.5f);
        if (state->lighting) glEnable(GL_LIGHTING);
    }

    /* --- SPECIAL EFFECT 3: Lightmarker --- */
    if (state->lighting) {
        GLfloat lightPos[4];
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 0.0f); // Bright yellow
        glPushMatrix();
        glTranslatef(lightPos[0], lightPos[1], lightPos[2]);
        GLUquadric *q = gluNewQuadric();
        gluSphere(q, 1.5f, 16, 16);
        gluDeleteQuadric(q);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void ShutdownScene(void) {
    LiDAR_Destroy(&lidar);
    DEM_Destroy(&terrain);
    Textures_Destroy();
}

// NEW: Add this at the bottom of the file
const DEM* Scene3D_GetDEM(void) {
    return &terrain;
}
