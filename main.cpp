// Хөвдөг арал - Win32 + OpenGL
#include "ui.h"
#include <windowsx.h>
#include <cwchar>
#include <cstdio>
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

static const bool USE_MSAA = false;   // асуудалгүй болсны дараа true болгож туршина
static bool keys[256], running = true;
static int width = 1280, height = 720, lastX, lastY;

LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CLOSE: running = false; return 0;
    case WM_SIZE: width = LOWORD(l) ? LOWORD(l) : 1; height = HIWORD(l) ? HIWORD(l) : 1; return 0;
    case WM_KILLFOCUS: memset(keys, 0, sizeof keys); return 0;
    case WM_KEYDOWN:
        keys[w & 255] = true;
        if (l & (1 << 30)) return 0;          // автомат давталтыг алгасах
        if (w == VK_ESCAPE) running = false;
        if (w == VK_RETURN) pressEnter();
        if (w == 'N') g.night = !g.night;
        if (w == 'R') resetGame();
        if (g.screen != 1) return 0;
        if (w == 'F') pressFish();
        if (w == 'E') pressUse();
        if (w == 'V') g.yaw = g.heading * PI / 180;      // нүүрийг нь харах
        if (w == VK_SPACE) {                              // давхар үсрэлт
            if (g.vy == 0) g.jumps = 0;
            if (g.jumps < 2) { g.vy = 8; g.jumps++; }
        }
        return 0;
    case WM_KEYUP: keys[w & 255] = false; return 0;
    case WM_LBUTTONDOWN: SetCapture(h); lastX = GET_X_LPARAM(l); lastY = GET_Y_LPARAM(l); return 0;
    case WM_LBUTTONUP: ReleaseCapture(); return 0;
    case WM_MOUSEMOVE:
        if (w & MK_LBUTTON) {
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            g.yaw -= (x - lastX) * .006f;
            g.pitch += (y - lastY) * .006f;
            g.pitch = g.pitch < .1f ? .1f : g.pitch > 1.4f ? 1.4f : g.pitch;
            lastX = x; lastY = y;
        }
        return 0;
    case WM_MOUSEWHEEL:
        g.dist -= GET_WHEEL_DELTA_WPARAM(w) / 120.f;
        g.dist = g.dist < 6 ? 6 : g.dist > 45 ? 45 : g.dist;
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void render() {
    glViewport(0, 0, width, height);
    if (g.night) glClearColor(.03f, .04f, .12f, 1); else glClearColor(.5f, .75f, .95f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawSky(g.night);
    // Камер (гуравдагч этгээдийн)
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(55, (double)width / height, .5, 300);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    gluLookAt(g.px + sinf(g.yaw) * cosf(g.pitch) * g.dist, g.py + 1.5 + sinf(g.pitch) * g.dist,
              g.pz + cosf(g.yaw) * cosf(g.pitch) * g.dist, g.px, g.py + 1.5, g.pz, 0, 1, 0);

    // Гэрэлтүүлэг: нар/сар ба цөөрмийн дэнлүү
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING); glEnable(GL_LIGHT0);
    float k = g.night ? .25f : 1;
    GLfloat dir[] = { .5f, 1, .3f, 0 }, dif[] = { .9f * k, .85f * k, g.night ? .5f : .8f, 1 };
    GLfloat amb[] = { .4f * k, .4f * k, .5f * k, 1 };
    glLightfv(GL_LIGHT0, GL_POSITION, dir);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, dif);
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb);
    GLfloat lamp[] = { POND_X, 3, POND_Z - POND_R - 1, 1 }, warm[] = { 1, .65f, .25f, 1 };
    glLightfv(GL_LIGHT1, GL_POSITION, lamp);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, warm);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, .12f);
    if (g.night) glEnable(GL_LIGHT1); else glDisable(GL_LIGHT1);

    drawWorld(lamp, k);
    glColor3f(.2f, .35f, .15f); sphere(g.px, g.py + .02f, g.pz, .7f, .01f, .7f);   // сүүдэр
    drawPlayer(g.px, g.py, g.pz, g.heading, g.swing, g.state != IDLE);
    if (g.state != IDLE) {                     // хөвүүр
        float a = g.heading * PI / 180;
        glColor3f(1, .1f, .1f);
        sphere(g.px + sinf(a) * 3, g.py + (g.state == BITE ? .25f + sinf(g.t * 25) * .15f : .45f),
               g.pz + cosf(a) * 3, .18f, .18f, .18f);
    }
    if (g.screen == 1) {                       // чиглүүлэгч сум
        float tx = 0, tz = 0;
        target(tx, tz);
        glDisable(GL_LIGHTING);
        glColor3f(1, .9f, 0);
        glPushMatrix();
        glTranslatef(g.px, g.py + 4.3f + sinf(g.t * 5) * .15f, g.pz);
        glRotatef(atan2f(tx - g.px, tz - g.pz) * 180 / PI, 0, 1, 0);
        gluCylinder(quad, .45, 0, 1.2, 12, 1);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }
    drawWater(POND_X, POND_Z, POND_R, g.t);    // тунгалаг тул хамгийн сүүлд

    // 2D HUD
    glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluOrtho2D(0, width, 0, height);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    drawUI(width, height);
}

// Ирмэгийг гөлгөр болгох (8x MSAA). Боломжгүй бол 0 буцаана.
static int smoothFormat(const PIXELFORMATDESCRIPTOR& pfd) {
    typedef BOOL(WINAPI* Choose)(HDC, const int*, const FLOAT*, UINT, int*, UINT*);
    HWND tmp = CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, 0, 0, 0, 0);
    HDC dc = GetDC(tmp);
    SetPixelFormat(dc, ChoosePixelFormat(dc, &pfd), &pfd);
    HGLRC rc = wglCreateContext(dc);
    wglMakeCurrent(dc, rc);
    Choose choose = (Choose)wglGetProcAddress("wglChoosePixelFormatARB");
    int format = 0;
    UINT n = 0;
    for (int samples = 8; (INT_PTR)choose > 3 && (INT_PTR)choose != -1 && !n && samples >= 2; samples /= 2) {
        const int a[] = { 0x2001, 1, 0x2010, 1, 0x2011, 1, 0x2014, 32, 0x2022, 24,
                          0x2041, 1, 0x2042, samples, 0 };
        choose(dc, a, nullptr, 1, &format, &n);
    }
    wglMakeCurrent(nullptr, nullptr);
    
    wglDeleteContext(rc);
    DestroyWindow(tmp);
    return n ? format : 0;
}

static void step(const char* s) { puts(s); fflush(stdout); }

int main() {
    step("1: start");
    //SetProcessDPIAware();                      // Windows-ийн томруулалтаас болж бүдгэрэхгүй
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"Island";
    if (!RegisterClassW(&wc)) {
        MessageBoxW(nullptr, L"Could not register the game window!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    HWND wnd = CreateWindowW(L"Island", L"Floating Islands", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                             100, 100, width, height, nullptr, nullptr, inst, nullptr);
    if (!wnd) {
        MessageBoxW(nullptr, L"Could not create the game window!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    step("2: window ok");
    HDC dc = GetDC(wnd);
    if (!dc) {
        MessageBoxW(nullptr, L"Could not get the window device context!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    PIXELFORMATDESCRIPTOR pfd = { sizeof pfd, 1 };
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    int format = USE_MSAA ? smoothFormat(pfd) : 0;
    int selectedFormat = format ? format : ChoosePixelFormat(dc, &pfd);
    if (!selectedFormat || !SetPixelFormat(dc, selectedFormat, &pfd)) {
        ReleaseDC(wnd, dc);
        DestroyWindow(wnd);
        MessageBoxW(nullptr, L"Could not select an OpenGL pixel format!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    step("3: pixel format ok");
    HGLRC rc = wglCreateContext(dc);
    if (!rc) {
        ReleaseDC(wnd, dc);
        DestroyWindow(wnd);
        MessageBoxW(nullptr, L"OpenGL context failed!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    wglMakeCurrent(dc, rc);
    if (!wglGetCurrentContext()) {
        wglDeleteContext(rc);
        ReleaseDC(wnd, dc);
        DestroyWindow(wnd);
        MessageBoxW(nullptr, L"Could not activate the OpenGL context!", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    ShowWindow(wnd, SW_MAXIMIZE);

    step("4: OpenGL context ok");
    initFonts(dc);
    step("5: fonts ok");
    initGraphics();
    step("6: textures ok");
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    resetGame();

    LARGE_INTEGER freq, prev, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&prev);
    bool first = true;
    while (running) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        QueryPerformanceCounter(&now);
        float dt = float(now.QuadPart - prev.QuadPart) / freq.QuadPart;
        prev = now;
        if (dt > .05f) dt = .05f;
        if (g.screen == 1) {
            g.sprint = keys[VK_SHIFT];
            update(dt, float(keys['W'] || keys[VK_UP]) - float(keys['S'] || keys[VK_DOWN]),
                       float(keys['D'] || keys[VK_RIGHT]) - float(keys['A'] || keys[VK_LEFT]));
            checkMissions();
        } else g.t += dt;
        render();
        SwapBuffers(dc);
        if (first) { step("7: first frame ok"); first = false; }
        Sleep(5);
    }
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(rc);
    DestroyWindow(wnd);
    return 0;
}
