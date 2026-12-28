
#include "gl_setup.h"
#include <math.h>

BOOL EnableOpenGL(HWND hwnd, HDC *hDC, HGLRC *hRC)
{
    PIXELFORMATDESCRIPTOR pfd;
    int format;

    *hDC = GetDC(hwnd);

    ZeroMemory(&pfd, sizeof(pfd));

    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW |
                  PFD_SUPPORT_OPENGL |
                  PFD_DOUBLEBUFFER;

    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    pfd.iLayerType = PFD_MAIN_PLANE;

    format = ChoosePixelFormat(*hDC, &pfd);

    if (!format || !SetPixelFormat(*hDC, format, &pfd))
        return FALSE;

    *hRC = wglCreateContext(*hDC);

    if (!*hRC || !wglMakeCurrent(*hDC, *hRC))
        return FALSE;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    glShadeModel(GL_SMOOTH);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    return TRUE;
}

void ReSizeGLScene(int width, int height)
{
    if (height == 0)
        height = 1;

    float aspect = (float)width / (float)height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glFrustum(
        -0.1 * aspect, 0.1 * aspect,
        -0.1, 0.1,
        0.1, 1000.0
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void DisableOpenGL(HWND hwnd, HDC hDC, HGLRC hRC)
{
    wglMakeCurrent(NULL, NULL);

    if (hRC)
        wglDeleteContext(hRC);

    if (hDC)
        ReleaseDC(hwnd, hDC);
}
