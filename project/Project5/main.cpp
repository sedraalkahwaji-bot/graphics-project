#define _CRT_SECURE_NO_WARNINGS
#include "GLHelpers.h"
#include <mmsystem.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "MathUtils.h"
#include "TextureManager.h"
#include "CollisionManager.h"
#include "Camera.h"

#include "Environment.h"
#include "ZoneResidential.h"
#include "ZoneKrustyKrab.h"
#include "ZoneJellyfishFields.h"
#include "ZoneHarbor.h"
#include "RocketPad.h"

Camera              gCamera;
Environment         gEnvironment;
ZoneResidential     gResidential;
ZoneKrustyKrab      gKrustyKrab;
ZoneJellyfishFields gJellyfishFields;
ZoneHarbor          gHarbor;
RocketPad           gRocketPad;

HWND   gHwnd = NULL;
HDC    gHDC  = NULL;
HGLRC  gHRC  = NULL;
GLuint gFontBase = 0;

int   gWinWidth      = 1280;
int   gWinHeight     = 720;
bool  gMouseLeftDown = false;
int   gLastMouseX    = 0;
int   gLastMouseY    = 0;
DWORD gLastTimeMs    = 0;
bool  gShowHUD       = true;
bool  gRunning       = true;

void buildHUDFont(HDC hDC) {
    gFontBase = glGenLists(96);
    HFONT font = CreateFontA(
        -18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, "Arial"
    );
    HFONT oldFont = (HFONT)SelectObject(hDC, font);
    wglUseFontBitmapsA(hDC, 32, 96, gFontBase);
    SelectObject(hDC, oldFont);
    DeleteObject(font);
}

void drawText2D(float x, float y, const char* text) {
    if (!text || gFontBase == 0) return;
    glRasterPos2f(x, y);
    glPushAttrib(GL_LIST_BIT);
    glListBase(gFontBase - 32);
    glCallLists((GLsizei)strlen(text), GL_UNSIGNED_BYTE, text);
    glPopAttrib();
}

void drawHUD() {
    if (!gShowHUD) return;

    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, gWinWidth, 0, gWinHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.02f, 0.12f, 0.22f, 0.65f);
    glBegin(GL_QUADS);
    glVertex2f(12.0f,  (float)gWinHeight - 150.0f);
    glVertex2f(580.0f, (float)gWinHeight - 150.0f);
    glVertex2f(580.0f, (float)gWinHeight - 12.0f);
    glVertex2f(12.0f,  (float)gWinHeight - 12.0f);
    glEnd();
    glDisable(GL_BLEND);

    char buf[256];
    glColor3f(0.95f, 0.98f, 1.0f);
sprintf(buf, "Camera [1/2/3]: %s", gCamera.getModeName());
drawText2D(22.0f, (float)gWinHeight - 36.0f, buf);

glColor3f(0.82f, 0.95f, 0.85f);
sprintf(buf, "Move: WASD + Mouse Drag | Swim Toggle [V]: %s",
        gCamera.isSwimMode() ? "ON (Q/Z up-down)" : "OFF");
drawText2D(22.0f, (float)gWinHeight - 64.0f, buf);

    glColor3f(1.0f, 0.92f, 0.55f);
    sprintf(buf, "Interact (Doors / Ferris Wheel): [E]  |  Pineapple Lamp: [F]");
    drawText2D(22.0f, (float)gWinHeight - 92.0f, buf);

    sprintf(buf, "Sine-Wave Rocket: Launch [L] / Reset [R] (%s)  |  Hide HUD: [H]",
            gRocketPad.isLaunched() ? "IN FLIGHT" : "READY");
    drawText2D(22.0f, (float)gWinHeight - 120.0f, buf);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    float globalAmb[] = { 0.22f, 0.36f, 0.44f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    glEnable(GL_LIGHT0);
    float sunDir[]  = { 0.35f, 1.0f, 0.25f, 0.0f };
    float sunDiff[] = { 0.72f, 0.92f, 0.98f, 1.0f };
    float sunSpec[] = { 0.80f, 0.95f, 1.00f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sunDir);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  sunDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpec);

    float matSpec[] = { 0.35f, 0.35f, 0.40f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 36.0f);

    gResidential.configureInteriorLight(); // GL_LIGHT1 (Point light)
    gKrustyKrab.configureInteriorLight();  // GL_LIGHT2 (Point light)
    gHarbor.configureSubSpotlight();       // GL_LIGHT3 (Moving Spotlight)
    gRocketPad.configurePadLight();        // GL_LIGHT4 (Tracking Spotlight)
}

void reshapeScene(int w, int h) {
    if (h <= 0) h = 1;
    if (w <= 0) w = 1;
    gWinWidth = w;
    gWinHeight = h;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)w / (double)h, 0.25, 220.0);
    glMatrixMode(GL_MODELVIEW);
}

void initOpenGL(HDC hDC) {
    glClearColor(0.05f, 0.32f, 0.48f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_FOG);
    float fogColor[4] = { 0.06f, 0.36f, 0.52f, 1.0f };
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, 0.0115f);
    glHint(GL_FOG_HINT, GL_NICEST);

    buildHUDFont(hDC);

    gTexMgr.initAll();
    gEnvironment.init();
    gResidential.init();
    gKrustyKrab.init();
    gJellyfishFields.init();
    gHarbor.init();
    gRocketPad.init();

    reshapeScene(gWinWidth, gWinHeight);
    gLastTimeMs = timeGetTime();
}

void renderFrame() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gCamera.applyView();
    setupLighting();

    gEnvironment.drawOpaque();
    gResidential.drawOpaque();
    gKrustyKrab.drawOpaque();
    gJellyfishFields.drawOpaque();
    gHarbor.drawOpaque();
    gRocketPad.drawOpaque();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    gEnvironment.drawTransparent();
    gResidential.drawTransparent();
    gKrustyKrab.drawTransparent();
    gJellyfishFields.drawTransparent();
    gHarbor.drawTransparent();
    gRocketPad.drawTransparent();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    drawHUD();

    SwapBuffers(gHDC);
}

void updateScene() {
    DWORD now = timeGetTime();
    float dt = (float)(now - gLastTimeMs) * 0.001f;
    gLastTimeMs = now;
    if (dt > 0.05f) dt = 0.05f;
    if (dt < 0.0001f) dt = 0.001f;

    gEnvironment.update(dt);
    gResidential.update(dt);
    gKrustyKrab.update(dt);
    gJellyfishFields.update(dt);
    gHarbor.update(dt);
    gRocketPad.update(dt);

    gCamera.setDriverTransform(gHarbor.getSubDriverPos(), gHarbor.getSubDriverLookAt());
    gCamera.update(dt);

    Vec3 pPos = gCamera.getPosition();
    gKrustyKrab.setPlayerPosForMirror(pPos);
    
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_SIZE:
        reshapeScene(LOWORD(lParam), HIWORD(lParam));
        return 0;

    case WM_KEYDOWN: {
        bool firstPress = ((lParam & 0x40000000) == 0);
        if (wParam < 256) {
            gCamera.setKey((unsigned char)wParam, true);
        }

        if (firstPress) {
            switch (wParam) {
            case VK_ESCAPE:
                gRunning = false;
                PostQuitMessage(0);
                break;
            case '1':
                gCamera.setMode(CAM_FREE_ROAM);
                break;
            case '2':
                gCamera.setMode(CAM_ORBIT);
                break;
            case '3':
                gCamera.setMode(CAM_DRIVERS_SEAT);
                break;
            case 'V':
                gCamera.toggleSwimMode();
                break;
            case 'E': {
                Vec3 p = gCamera.getPosition();
                gResidential.interact(p);
                gKrustyKrab.interact(p);
                gJellyfishFields.interact(p);
                gHarbor.interact(p);
                break;
            }
            case 'F':
                gResidential.toggleInteriorLight();
                break;
            case 'L':
                gRocketPad.launch();
                break;
            case 'R':
                gRocketPad.reset();
                break;
    
            case 'H':
                gShowHUD = !gShowHUD;
                break;
            case VK_OEM_PLUS:
            case VK_ADD:
                gCamera.handleZoom(-4.0f);
                break;
            case VK_OEM_MINUS:
            case VK_SUBTRACT:
                gCamera.handleZoom(4.0f);
                break;
            }
        }
        return 0;
    }

    case WM_KEYUP:
        if (wParam < 256) {
            gCamera.setKey((unsigned char)wParam, false);
        }
        return 0;

    case WM_LBUTTONDOWN:
        gMouseLeftDown = true;
        gLastMouseX = (short)LOWORD(lParam);
        gLastMouseY = (short)HIWORD(lParam);
        SetCapture(hWnd);
        return 0;

    case WM_LBUTTONUP:
        gMouseLeftDown = false;
        ReleaseCapture();
        return 0;

    case WM_MOUSEMOVE:
        if (gMouseLeftDown) {
            int mx = (short)LOWORD(lParam);
            int my = (short)HIWORD(lParam);
            gCamera.handleMouseDrag(mx - gLastMouseX, my - gLastMouseY);
            gLastMouseX = mx;
            gLastMouseY = my;
        }
        return 0;

    case WM_MOUSEWHEEL: {
        short delta = GET_WHEEL_DELTA_WPARAM(wParam);
        gCamera.handleZoom(delta > 0 ? -4.0f : 4.0f);
        return 0;
    }

    case WM_CLOSE:
    case WM_DESTROY:
        gRunning = false;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

bool createOpenGLWindow(const char* title, int width, int height) {
    HINSTANCE hInstance = GetModuleHandleA(NULL);

    WNDCLASSA wc;
    memset(&wc, 0, sizeof(wc));
    wc.style         = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "BikiniBottomGLClass";

    if (!RegisterClassA(&wc)) {
        return false;
    }

    RECT rect = { 0, 0, width, height };
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    gHwnd = CreateWindowA(
        "BikiniBottomGLClass",
        title,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        80, 50,
        rect.right - rect.left,
        rect.bottom - rect.top,
        NULL, NULL, hInstance, NULL
    );

    if (!gHwnd) return false;

    gHDC = GetDC(gHwnd);

    PIXELFORMATDESCRIPTOR pfd;
    memset(&pfd, 0, sizeof(pfd));
    pfd.nSize        = sizeof(pfd);
    pfd.nVersion     = 1;
    pfd.dwFlags      = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType   = PFD_TYPE_RGBA;
    pfd.cColorBits   = 32;
    pfd.cDepthBits   = 24;
    pfd.cStencilBits = 8; // Required for Krusty Krab real-time Stencil Mirror!
    pfd.iLayerType   = PFD_MAIN_PLANE;

    int pixelFormat = ChoosePixelFormat(gHDC, &pfd);
    if (!pixelFormat) return false;
    if (!SetPixelFormat(gHDC, pixelFormat, &pfd)) return false;

    gHRC = wglCreateContext(gHDC);
    if (!gHRC) return false;
    if (!wglMakeCurrent(gHDC, gHRC)) return false;

    return true;
}

void cleanupOpenGL() {
    if (gFontBase) {
        glDeleteLists(gFontBase, 96);
        gFontBase = 0;
    }
    if (gHRC) {
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(gHRC);
        gHRC = NULL;
    }
    if (gHDC && gHwnd) {
        ReleaseDC(gHwnd, gHDC);
        gHDC = NULL;
    }
    if (gHwnd) {
        DestroyWindow(gHwnd);
        gHwnd = NULL;
    }
}

int main() {
    if (!createOpenGLWindow("Bikini Bottom 3D - Computer Graphics Project (Damascus University)", gWinWidth, gWinHeight)) {
        MessageBoxA(NULL, "Failed to initialize OpenGL Window!", "Error", MB_OK | MB_ICONERROR);
        return -1;
    }

    initOpenGL(gHDC);

    MSG msg;
    while (gRunning) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                gRunning = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        if (gRunning) {
            updateScene();
            renderFrame();
        }
    }

    cleanupOpenGL();
    return 0;
}
