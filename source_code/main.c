#include <windows.h>
#include <GL/gl.h>
#include "gl_setup.h"
#include "scene3d.h"
#include "interact.h"
#include "font.h"

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

static BOOL glReady = FALSE;
static float pickX = 0.0f, pickY = 0.0f, pickZ = 0.0f;
static int hasPick = 0;
static int fps = 0, frameCount = 0;
static DWORD lastTime = 0;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEXA wc = {0};
    HWND hwnd;
    HDC hDC;
    HGLRC hRC;
    MSG msg = {0};
    BOOL bQuit = FALSE;

    wc.cbSize = sizeof(WNDCLASSEXA);
    // FIX A: Add CS_DBLCLKS to enable WM_LBUTTONDBLCLK messages
    wc.style = CS_OWNDC | CS_DBLCLKS;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = "IGUIDI 20231141 GeoTerrain3D";

    if (!RegisterClassExA(&wc)) return 0;

    hwnd = CreateWindowExA(0, "IGUIDI 20231141 GeoTerrain3D", "GeoTerrain 3D — DEM & LiDAR Explorer",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1100, 750, NULL, NULL, hInstance, NULL);
    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);

    if (!EnableOpenGL(hwnd, &hDC, &hRC)) {
        DestroyWindow(hwnd);
        return 0;
    }
    glReady = TRUE;

    RECT rect;
    GetClientRect(hwnd, &rect);
    ReSizeGLScene(rect.right - rect.left, rect.bottom - rect.top);

    if (!BuildFont(hDC)) {
        MessageBox(hwnd, "Failed to initialize OpenGL fonts.", "GeoTerrain 3D", MB_OK | MB_ICONERROR);
        DisableOpenGL(hwnd, hDC, hRC);
        DestroyWindow(hwnd);
        return 0;
    }

    // FIX B: Explicitly initialize the scene before the rendering loop
    if (!InitializeScene()) {
        MessageBox(hwnd, "Failed to initialize scene data.", "GeoTerrain 3D", MB_OK | MB_ICONERROR);
        KillFont();
        DisableOpenGL(hwnd, hDC, hRC);
        DestroyWindow(hwnd);
        return 0;
    }

    lastTime = GetTickCount();

    while (!bQuit) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) bQuit = TRUE;
            else { TranslateMessage(&msg); DispatchMessage(&msg); }
        } else {
            frameCount++;
            DWORD currentTime = GetTickCount();
            if (currentTime - lastTime >= 1000) {
                fps = frameCount;
                frameCount = 0;
                lastTime = currentTime;
            }

            DrawGLScene();

            // FIX: Use the getter to safely access the DEM for the HUD
            Font_DrawHUD(Scene3D_GetDEM(), Interact_GetState(), pickX, pickY, pickZ, hasPick, fps);

            SwapBuffers(hDC);
            Sleep(1);
        }
    }

    glReady = FALSE;
    KillFont();
    ShutdownScene();
    DisableOpenGL(hwnd, hDC, hRC);
    DestroyWindow(hwnd);

    return (int)msg.wParam;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CLOSE: DestroyWindow(hwnd); return 0;
        case WM_DESTROY: PostQuitMessage(0); return 0;
        case WM_SIZE:
            if (glReady) ReSizeGLScene(LOWORD(lParam), HIWORD(lParam));
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) { DestroyWindow(hwnd); return 0; }
            Interact_HandleKey(wParam);
            return 0;
        case WM_LBUTTONDOWN:
            SetCapture(hwnd);
            Interact_MouseDown(1, LOWORD(lParam), HIWORD(lParam));
            return 0;
        case WM_RBUTTONDOWN:
            SetCapture(hwnd);
            Interact_MouseDown(2, LOWORD(lParam), HIWORD(lParam));
            return 0;
        case WM_LBUTTONUP:
            Interact_MouseUp(1);
            if (!GetAsyncKeyState(VK_RBUTTON)) ReleaseCapture();
            return 0;
        case WM_RBUTTONUP:
            Interact_MouseUp(2);
            if (!GetAsyncKeyState(VK_LBUTTON)) ReleaseCapture();
            return 0;
        case WM_MOUSEMOVE:
            Interact_MouseMove(LOWORD(lParam), HIWORD(lParam));
            return 0;
        case WM_MOUSEWHEEL:
            Interact_MouseWheel((short)HIWORD(wParam));
            return 0;
        case WM_LBUTTONDBLCLK: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            // Pass the actual DEM pointer now for robust picking
            hasPick = Interact_PickTerrain(x, y, Scene3D_GetDEM(), &pickX, &pickY, &pickZ);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}
