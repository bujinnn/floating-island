#pragma once
// Дэлгэцүүд: нүүр, даалгавар биелсэн, баяр; HUD ба чиглүүлэгч сум
#pragma once

// Дэлгэцүүд: нүүр, даалгавар биелсэн, баяр; HUD ба чиглүүлэгч сум

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#ifndef WINVER
#define WINVER 0x0600
#endif

#include "world.h"
#include <cwchar>
#include <wchar.h>

#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#endif
static GLuint fontSmall, fontBig;
static HDC textDC;
static HFONT hSmall, hBig;
const int MISSIONS = 6;
static const wchar_t* NAMES[MISSIONS] = { L"Collect crystals (all islands)", L"Catch fish at the pond (F)",
    L"Catch butterflies (north)", L"Light the torches (west, E)", L"Pick apples (north-east)", L"Jump for stars (south-west)" };

inline void initFonts(HDC dc) {
    textDC = dc;
    hSmall = CreateFontW(-20, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Comic Sans MS");
    hBig = CreateFontW(-48, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Comic Sans MS");
    fontSmall = glGenLists(128); SelectObject(dc, hSmall); wglUseFontBitmapsW(dc, 0, 128, fontSmall);
    fontBig = glGenLists(128); SelectObject(dc, hBig); wglUseFontBitmapsW(dc, 0, 128, fontBig);
}

// center=true бол x нь мөрийн гол
inline void text(int x, int y, const wchar_t* s, bool big = false, bool center = false) {
    if (center) {
        SIZE sz;
        SelectObject(textDC, big ? hBig : hSmall);
        GetTextExtentPoint32W(textDC, s, (int)wcslen(s), &sz);
        x -= sz.cx / 2;
    }
    glRasterPos2i(x, y);
    glListBase(big ? fontBig : fontSmall);
    glCallLists((GLsizei)wcslen(s), GL_UNSIGNED_SHORT, s);
}

inline int done(int m) {
    const int v[MISSIONS] = { g.crystals, g.fish, g.bugs, g.torches, g.apples, g.stars };
    return v[m];
}
inline int goal(int m) {
    const int v[MISSIONS] = { CRYSTALS, GOAL_FISH, BUGS, TORCHES, APPLES, STARS };
    return v[m];
}

inline void checkMissions() {
    if (g.won) { g.screen = 3; return; }
    for (int m = 0; m < MISSIONS; m++)
        if (done(m) >= goal(m) && !(g.seen & (1 << m))) {
            g.seen |= 1 << m; g.card = m; g.screen = 2; return;
        }
}

inline void pressEnter() {
    if (g.screen == 3) resetGame();
    else g.screen = 1;
}

// Дараагийн зорилгын байрлал
inline void target(float& x, float& z) {
    float y, best = 1e9f;
    auto take = [&](float tx, float tz) {
        float d = hypotf(tx - g.px, tz - g.pz);
        if (d < best) { best = d; x = tx; z = tz; }
    };
    int m = 0;
    while (m < MISSIONS && done(m) >= goal(m)) m++;
    if (m == 0) { for (int i = 0; i < CRYSTALS; i++) if (!g.taken[i]) take(g.cx[i], g.cz[i]); }
    else if (m == 1) take(POND_X, POND_Z);
    else if (m == 2) { float a, c; for (int i = 0; i < BUGS; i++) if (!g.bugTaken[i]) { bugPos(i, a, y, c); take(a, c); } }
    else if (m == 3) { for (int i = 0; i < TORCHES; i++) if (!g.lit[i]) take(TORCH[i][0], TORCH[i][1]); }
    else if (m < MISSIONS) {
        float a, c;
        for (int i = 0; i < 5; i++)
            if (!(m == 4 ? g.apple[i] : g.star[i])) { itemPos(m, i, a, y, c); take(a, c); }
    } else take(ISLES[1].x, ISLES[1].z);
    // өөр арал дээр байвал эхлээд гүүр рүү чиглүүлнэ
    int from = 0, to = 0;
    for (int i = 1; i < ISLE_N; i++) {
        if (hypotf(g.px - ISLES[i].x, g.pz - ISLES[i].z) < ISLES[i].r) from = i;
        if (hypotf(x - ISLES[i].x, z - ISLES[i].z) < ISLES[i].r) to = i;
    }
    int via = from != to ? (from ? from : to) : 0;
    if (via) {
        float bx = ISLES[via].x, bz = ISLES[via].z, d = hypotf(bx, bz);
        float r = from ? ISLAND_R - 2 : ISLAND_R + 1;
        if (from || hypotf(g.px, g.pz) < ISLAND_R - 2) {
            if (from) { x = bx / d * r; z = bz / d * r; }
            else { x = bx / d * (ISLAND_R - 1); z = bz / d * (ISLAND_R - 1); }
        }
    }
}

inline void rect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

// Бүтэн дэлгэцийн хуудас, гол хэсэгт нь бүжиглэж буй хүүхэд
inline void page(int w, int h, float r, float gr, float b) {
    glBegin(GL_QUADS);
    glColor3f(r * .4f, gr * .4f, b * .6f); glVertex2i(0, 0); glVertex2i(w, 0);
    glColor3f(r, gr, b); glVertex2i(w, h); glVertex2i(0, h);
    glEnd();
    for (int i = 0; i < 150; i++) {            // унах конфетти
        float x = (float)(i * 97 % w), y = h - fmodf(g.t * (60 + i % 7 * 20) + i * 53, (float)h);
        glColor3f((i % 3) * .5f, ((i + 1) % 4) * .33f, ((i + 2) % 5) * .25f);
        rect(x + sinf(g.t * 3 + i) * 12, y, 8, 12);
    }
    glClear(GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluPerspective(40, (double)w / h, .5, 50);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity(); gluLookAt(0, 1.6, 9, 0, 1.4, 0, 0, 1, 0);
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING);
    float jump = fabsf(sinf(g.t * 4)) * (g.screen == 0 ? .1f : .6f);
    glColor3f(1, .85f, .2f); sphere(0, -.15f, 0, 1.5f, .12f, 1.5f);   // тавцан
    drawPlayer(0, jump, 0, sinf(g.t * (g.screen == 3 ? 3 : 1)) * 35, sinf(g.t * 8) * 55, false);
    glDisable(GL_DEPTH_TEST); glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW); glPopMatrix();
    glColor3f(1, 1, 1);
}

inline void drawUI(int w, int h) {
    wchar_t s[128];
    int cx = w / 2;
    if (g.screen == 0) {
        page(w, h, .25f, .7f, 1);
        text(cx, h - 70, L"FLOATING ISLANDS", true, true);
        text(cx, h - 110, L"Help the kid finish 6 missions, then open the treasure chest!", false, true);
        for (int m = 0; m < MISSIONS; m++) text(30, 200 - m * 28, NAMES[m]);
        text(cx, 20, L"Press ENTER to play", false, true);
    } else if (g.screen == 2) {
        page(w, h, .3f, .85f, .4f);
        text(cx, h - 90, L"MISSION COMPLETE!", true, true);
        text(cx, h - 135, NAMES[g.card], false, true);
        int n = 0;
        for (int m = 0; m < MISSIONS; m++) n += done(m) >= goal(m);
        _snwprintf(s, 128, L"%d of %d missions done", n, MISSIONS);
        s[127] = L'\0';
        text(cx, 80, s, false, true);
        text(cx, 40, n == MISSIONS ? L"Press ENTER, then open the chest on the east island (E)" : L"Press ENTER to continue", false, true);
    } else if (g.screen == 3) {
        page(w, h, 1, .45f, .8f);
        text(cx, h - 90, L"YOU ARE THE ISLAND HERO!", true, true);
        _snwprintf(s, 128, L"Your time: %d s   Rank: %ls", (int)g.clock, g.clock < 240 ? L"GOLD" : g.clock < 420 ? L"SILVER" : L"BRONZE");
        s[127] = L'\0';
        text(cx, h - 135, s, false, true);
        text(cx, 40, L"Press ENTER to play again", false, true);
    } else {
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(.05f, .08f, .25f, .65f);
        rect(10, h - 220.f, 400, 210);
        rect(10, 8, w - 20.f, 70);
        glDisable(GL_BLEND);
        for (int m = 0; m < MISSIONS; m++) {
            if (done(m) >= goal(m)) glColor3f(.4f, 1, .4f); else glColor3f(1, 1, 1);
            _snwprintf(s, 128, L"%ls %d/%d", NAMES[m], done(m) < goal(m) ? done(m) : goal(m), goal(m));
            s[127] = L'\0';
            text(22, h - 40 - m * 32, s);
        }
        glColor3f(1, .9f, .2f);
        if (g.msgTime > 0) text(cx, 48, g.msg, false, true);
        _snwprintf(s, 128, L"Time %d s   (under 240 = GOLD)", (int)g.clock);
        s[127] = L'\0';
        text(w - 330, h - 35, s);
        if (grab(false)) text(cx, 100, L"Press E to grab!", true, true);
        glColor3f(1, 1, 1);
        text(cx, 18, L"WASD move | Shift run | Space x2 double jump | E grab/use | F fish | V see face | Mouse camera", false, true);
    }
}
