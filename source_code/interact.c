#include <GL/gl.h>
#include <GL/glu.h> // Required for gluUnProject
#include "interact.h"

static InteractionState controls;

void Interact_Initialize(void) {
    controls.cameraYaw = 0.0f;
    controls.cameraPitch = 35.0f;
    controls.cameraDistance = 35.0f;
    controls.cameraX = 0.0f;
    controls.cameraY = 0.0f;
    controls.wireframe = 0;
    controls.showTerrain = 1;
    controls.showLiDAR = 1; // Enabled by default for demo
    controls.showContours = 0;
    controls.showHillshade = 1; // Enabled by default for stunning look
    controls.lighting = 1;
    controls.reflection = 0;
    controls.shadows = 0;
    controls.fog = 0;
    controls.elevationColor = 0; // Default to texture mode
    controls.lidarPointSize = 3.0f;
    controls.leftMouseDown = 0;
    controls.rightMouseDown = 0;
    controls.lastMouseX = 0;
    controls.lastMouseY = 0;
}

void Interact_HandleKey(WPARAM key) {
    switch (key) {
        case 'W': controls.wireframe = !controls.wireframe; break;
        case '1': controls.showTerrain = !controls.showTerrain; break;
        case '2': controls.showLiDAR = !controls.showLiDAR; break;
        case '3': controls.showContours = !controls.showContours; break;
        case '4': controls.showHillshade = !controls.showHillshade; break;
        case 'L': controls.lighting = !controls.lighting; break;
        case 'R': controls.reflection = !controls.reflection; break;
        case 'S': controls.shadows = !controls.shadows; break;
        case 'F': controls.fog = !controls.fog; break;
        case 'C': controls.elevationColor = !controls.elevationColor; break;
        case VK_ADD: case VK_OEM_PLUS:
            if (controls.lidarPointSize < 15.0f) controls.lidarPointSize += 1.0f;
            break;
        case VK_SUBTRACT: case VK_OEM_MINUS:
            if (controls.lidarPointSize > 1.0f) controls.lidarPointSize -= 1.0f;
            break;
        case VK_LEFT: controls.cameraX -= 1.0f; break;
        case VK_RIGHT: controls.cameraX += 1.0f; break;
        case VK_UP: controls.cameraY += 1.0f; break;
        case VK_DOWN: controls.cameraY -= 1.0f; break;
    }
}

void Interact_MouseDown(int button, int x, int y) {
    if (button == 1) controls.leftMouseDown = 1;
    if (button == 2) controls.rightMouseDown = 1;
    controls.lastMouseX = x;
    controls.lastMouseY = y;
}

void Interact_MouseUp(int button) {
    if (button == 1) controls.leftMouseDown = 0;
    if (button == 2) controls.rightMouseDown = 0;
}

void Interact_MouseMove(int x, int y) {
    int dx = x - controls.lastMouseX;
    int dy = y - controls.lastMouseY;

    if (controls.leftMouseDown) {
        controls.cameraYaw += dx * 0.5f;
        controls.cameraPitch += dy * 0.5f;
        if (controls.cameraPitch > 85.0f) controls.cameraPitch = 85.0f;
        if (controls.cameraPitch < 5.0f) controls.cameraPitch = 5.0f;
    }
    if (controls.rightMouseDown) {
        controls.cameraX -= dx * 0.05f;
        controls.cameraY += dy * 0.05f;
    }
    controls.lastMouseX = x;
    controls.lastMouseY = y;
}

void Interact_MouseWheel(short delta) {
    controls.cameraDistance -= delta * 0.005f;
    if (controls.cameraDistance < 8.0f) controls.cameraDistance = 8.0f;
    if (controls.cameraDistance > 150.0f) controls.cameraDistance = 150.0f;
}

void Interact_ApplyCamera(void) {
    glTranslatef(0.0f, 0.0f, -controls.cameraDistance);
    glRotatef(controls.cameraPitch, 1.0f, 0.0f, 0.0f);
    glRotatef(controls.cameraYaw, 0.0f, 1.0f, 0.0f);
    glTranslatef(-controls.cameraX, 0.0f, -controls.cameraY);
}

const InteractionState *Interact_GetState(void) {
    return &controls;
}


// Ensure this function is present at the bottom of interact.c
int Interact_PickTerrain(int mouseX, int mouseY, const DEM *dem, float *outX, float *outY, float *outZ) {
    GLint viewport[4];
    GLdouble modelview[16], projection[16];
    GLfloat winZ;
    GLdouble posX, posY, posZ;

    glGetIntegerv(GL_VIEWPORT, viewport);
    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);

    GLfloat winX = (GLfloat)mouseX;
    GLfloat winY = (GLfloat)viewport[3] - (GLfloat)mouseY;

    glReadPixels(mouseX, (int)winY, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &winZ);
    if (winZ > 0.999f) return 0; // Clicked on background

    gluUnProject(winX, winY, winZ, modelview, projection, viewport, &posX, &posY, &posZ);
    *outX = (float)posX;
    *outY = (float)posY;
    *outZ = (float)posZ;
    return 1;
}
