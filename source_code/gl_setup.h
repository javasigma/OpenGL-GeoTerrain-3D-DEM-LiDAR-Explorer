
#ifndef GL_SETUP_H_INCLUDED
#define GL_SETUP_H_INCLUDED

#include <windows.h>
#include <GL/gl.h>

BOOL EnableOpenGL(HWND hwnd, HDC *hDC, HGLRC *hRC);
void DisableOpenGL(HWND hwnd, HDC hDC, HGLRC hRC);
void ReSizeGLScene(int width, int height);

#endif // GL_SETUP_H_INCLUDED
