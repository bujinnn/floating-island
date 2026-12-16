#pragma once
// Тэнгэр, арлууд, гүүр, чимэглэл
#include "game.h"

inline void drawSky(bool night) {
    glDisable(GL_DEPTH_TEST); glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glBegin(GL_QUADS);                         // өнгөний шилжилт
    if (night) glColor3f(.12f, .1f, .28f); else glColor3f(.55f, .92f, 1);
    glVertex2f(-1, -1); glVertex2f(1, -1);
    if (night) glColor3f(0, 0, .06f); else glColor3f(.02f, .28f, .85f);
    glVertex2f(1, 1); glVertex2f(-1, 1);
    glEnd();
}

inline bool nearBridge(float x, float z) {
    for (int i = 1; i < ISLE_N; i++) {
        float bx = ISLES[i].x, bz = ISLES[i].z, d = hypotf(bx, bz);
        if (x * bx + z * bz > 0 && fabsf(x * bz - z * bx) / d < 2.6f) return true;
    }
    return false;
}

inline void drawScenery() {
    int n = 0;
    for (const Isle& a : ISLES) {
        int count = (int)(a.r * 1.8f);
        for (int i = 0; i < count; i++, n++) {     // 3 төрлийн мод
            float an = i * 2 * PI / count + .2f, r = a.r - 1.2f - (i % 3) * .5f;
            float x = a.x + cosf(an) * r, z = a.z + sinf(an) * r;
            if (nearBridge(x, z) || hypotf(x - POND_X, z - POND_Z) < POND_R + 2) continue;
            float vx = sinf(g.yaw) * cosf(g.pitch) * g.dist, vz = cosf(g.yaw) * cosf(g.pitch) * g.dist;
            float u = ((x - g.px) * vx + (z - g.pz) * vz) / (vx * vx + vz * vz);
            u = u < 0 ? 0 : u > 1 ? 1 : u;
            if (hypotf(x - g.px - vx * u, z - g.pz - vz * u) < 2.5f) continue;
            glPushMatrix();
            glTranslatef(x, a.y, z);
            float sc = .7f + (n % 4) * .12f;
            glScalef(sc, sc, sc);
            if (n % 3 == 0) drawTree(0, 0, g.t + n);
            else if (n % 3 == 1) {                 // сакура
                glColor3f(.45f, .25f, .15f); sphere(0, 1, 0, .25f, 1.2f, .25f);
                glColor3f(1, .6f, .78f); sphere(0, 2.6f, 0, 1.3f, 1, 1.3f);
                glColor3f(1, .78f, .88f); sphere(.7f, 3.1f, .3f, .8f, .7f, .8f); sphere(-.8f, 2.9f, -.2f, .7f, .6f, .7f);
            } else {                               // гацуур
                glColor3f(.45f, .25f, .15f); sphere(0, .5f, 0, .2f, .7f, .2f);
                for (int j = 0; j < 3; j++) {
                    glColor3f(.05f, .45f + j * .1f, .3f);
                    glPushMatrix(); glTranslatef(0, .8f + j * .8f, 0); glRotatef(-90, 1, 0, 0);
                    gluCylinder(quad, 1.3f - j * .3f, 0, 1.5f, 14, 1);
                    glPopMatrix();
                }
            }
            glPopMatrix();
        }
        for (int i = 0; i < (int)a.r * 12; i++) {  // өвс, мөөг
            float an = i * 1.7f, r = a.r * sqrtf((i % 29) / 30.f);
            float x = a.x + cosf(an) * r, z = a.z + sinf(an) * r;
            if (hypotf(x - POND_X, z - POND_Z) < POND_R + .7f) continue;
            glColor3f(.35f, .75f, .15f); sphere(x, a.y + .1f, z, .06f, .25f, .06f);
            if (i % 17 == 0) {
                glColor3f(1, 1, .9f); sphere(x + .4f, a.y + .15f, z, .1f, .2f, .1f);
                glColor3f(.95f, .15f, .15f); sphere(x + .4f, a.y + .38f, z, .28f, .16f, .28f);
            }
        }
        for (int w = 0; w < 4; w++) {              // арал бүрд 4 хүрхрээ
            float an = w * PI / 2 + .75f;
            if (nearBridge(a.x + cosf(an) * a.r, a.z + sinf(an) * a.r)) an += .4f;
            glPushMatrix();
            glTranslatef(a.x, a.y, a.z);
            glRotatef(-an * 180 / PI, 0, 1, 0);
            glTranslatef(a.r, 0, 0);
            glColor3f(.25f, .65f, 1); sphere(-.8f, .04f, 0, 1.1f, .08f, 1);
            for (int i = 0; i < 70; i++) {
                float f = fmodf(g.t * .7f + i * .618f, 1);
                glColor3f(.45f + (i % 3) * .25f, .8f + (i % 2) * .2f, 1);
                sphere(.2f + f * 1.5f, -f * f * 15, (i % 7 - 3) * .24f, .16f, .7f, .16f);
            }
            glColor3f(1, 1, 1);
            for (int i = 0; i < 6; i++) sphere(.1f, .1f + sinf(g.t * 8 + i) * .08f, (i - 2.5f) * .3f, .25f, .2f, .25f);
            glPopMatrix();
        }
    }
    for (int i = 0; i < 5; i++) {
        float x, y, z;
        itemPos(4, i, x, y, z);
        if (!g.apple[i]) {
            glColor3f(.95f, .1f, .15f); sphere(x, y + sinf(g.t * 3 + i) * .2f, z, .4f, .38f, .4f);
            glColor3f(.2f, .7f, .1f); sphere(x + .15f, y + .45f + sinf(g.t * 3 + i) * .2f, z, .2f, .06f, .1f);
        }
        itemPos(5, i, x, y, z);
        if (!g.star[i]) {
            glDisable(GL_LIGHTING);
            glColor3f(1, .9f, .15f);
            glPushMatrix(); glTranslatef(x, y, z); glRotatef(g.t * 70, 0, 1, 0);
            sphere(0, 0, 0, .7f, .13f, .13f); sphere(0, 0, 0, .13f, .7f, .13f); sphere(0, 0, 0, .25f, .25f, .25f);
            glPopMatrix();
            glEnable(GL_LIGHTING);
        }
    }
}

inline void drawWorld(const float* lamp, float k) {
    for (const Isle& a : ISLES) {
        glPushMatrix();
        glTranslatef(a.x, a.y, a.z);
        drawIsland(a.r);
        for (int i = 0; i < (int)a.r * 2; i++) {   // цэцэг
            float an = i * 2.4f, r = a.r * (.35f + (i % 7) * .09f);
            glColor3f(1, i % 3 * .4f, i % 2 * .8f);
            sphere(cosf(an) * r, .12f, sinf(an) * r, .14f, .12f, .14f);
        }
        for (int i = 0; i < 4; i++) {              // эргэлдэх хөвдөг чулуу
            float an = g.t * .15f + i * 1.6f;
            glColor3f(.6f, .35f, .5f);
            sphere(cosf(an) * (a.r + 2), -4 - i + sinf(g.t + i), sinf(an) * (a.r + 2), .8f, .6f, .8f);
        }
        glPopMatrix();
    }
    for (int i = 1; i < ISLE_N; i++) {             // модон гүүр
        const Isle& b = ISLES[i];
        float d = hypotf(b.x, b.z), ux = b.x / d, uz = b.z / d;
        for (float s = ISLAND_R - .5f; s < d - b.r + .7f; s += .7f) {
            float h = 0;
            ground(ux * s, uz * s, h);
            glPushMatrix();
            glTranslatef(ux * s, h - .1f, uz * s);
            glRotatef(atan2f(ux, uz) * 180 / PI, 0, 1, 0);
            glColor3f(.65f, .4f, .2f); box(2.6f, .15f, .6f);
            for (int e = -1; e <= 1; e += 2) {
                glPushMatrix(); glTranslatef(e * 1.3f, .5f, 0); box(.12f, 1, .12f); glPopMatrix();
            }
            glPopMatrix();
        }
    }
    drawScenery();
    for (int i = 0; i < 24; i++) {                 // цөөрмийн хүрээ
        float a = i * 2 * PI / 24;
        glColor3f(.7f, .65f, .75f);
        sphere(POND_X + cosf(a) * POND_R, .15f, POND_Z + sinf(a) * POND_R, .65f, .35f, .65f);
    }
    glColor3f(.3f, .2f, .1f);
    glPushMatrix(); glTranslatef(lamp[0], 1.3f, lamp[2]); box(.2f, 2.6f, .2f); glPopMatrix();
    glColor3f(1, .85f, .3f); sphere(lamp[0], 2.7f, lamp[2], .25f, .25f, .25f);
    for (int i = 0; i < 6; i++) {                  // загас
        float a = g.t * (.4f + i * .08f) + i, r = 1.2f + i * .55f;
        drawFish(POND_X + cosf(a) * r, .15f, POND_Z + sinf(a) * r, -a * 180 / PI, g.t + i);
    }
    for (int i = 0; i < CRYSTALS; i++) {
        float h = 0;
        ground(g.cx[i], g.cz[i], h);
        if (g.taken[i]) continue;
        glPushMatrix(); glTranslatef(0, h, 0); drawCrystal(g.cx[i], g.cz[i], g.t); glPopMatrix();
    }
    for (int i = 0; i < BUGS; i++) {               // далавчаа дэвдэг эрвээхэй
        if (g.bugTaken[i]) continue;
        float x, y, z;
        bugPos(i, x, y, z);
        for (int e = -1; e <= 1; e += 2) {
            glPushMatrix(); glTranslatef(x, y, z);
            glRotatef(e * sinf(g.t * 14 + i) * 55, 0, 0, 1);
            glColor3f(1, .35f + i * .1f, .8f);
            sphere(e * .3f, 0, 0, .3f, .03f, .22f);
            glPopMatrix();
        }
    }
    for (int i = 0; i < TORCHES; i++) {
        glPushMatrix(); glTranslatef(TORCH[i][0], -1.2f, TORCH[i][1]);
        glColor3f(.35f, .2f, .1f); box(.3f, 1.6f, .3f);
        if (g.lit[i]) {
            glDisable(GL_LIGHTING);
            glColor3f(1, .6f, .05f); sphere(0, 1.2f, 0, .3f, .5f + sinf(g.t * 12 + i) * .1f, .3f);
            glEnable(GL_LIGHTING);
        }
        glPopMatrix();
    }
    glPushMatrix(); glTranslatef(ISLES[1].x, 3.5f, ISLES[1].z);   // эрдэнэсийн авдар
    glColor3f(.55f, .3f, .1f); box(2, 1, 1.3f);
    if (g.won) { glColor3f(1, .85f, .1f); sphere(0, .5f, 0, .8f, .4f, .5f); }
    glTranslatef(0, .5f, -.65f);
    glRotatef(g.won ? -110.f : 0, 1, 0, 0);
    glTranslatef(0, .15f, .65f);
    glColor3f(.9f, .7f, .15f); box(2.1f, .3f, 1.4f);
    glPopMatrix();
    for (int i = 0; i < 40; i++) {                 // доогуур хөвөх үүлс
        float x = fmodf(i * 37 + g.t * 1.2f, 160) - 80, z = (float)(i * 53 % 140) - 90, y = -17.f - i % 4 * 2;
        glColor3f(k, k, k + (g.night ? .1f : 0));
        sphere(x, y, z, 5, 2.5f, 4);
        sphere(x + 4, y - .5f, z + 1, 3.5f, 2, 3);
        sphere(x - 3.5f, y, z - 1, 3, 2.2f, 3);
    }
    if (g.won) {                                   // солонго
        const float c[6][3] = { {1,0,0},{1,.5f,0},{1,1,0},{0,.8f,0},{0,.4f,1},{.5f,0,.8f} };
        glDisable(GL_LIGHTING);
        for (int j = 0; j < 6; j++) {
            glColor3fv(c[j]);
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= 40; i++)
                for (int e = 0; e < 2; e++) {
                    float r = 45.f - j - e, a = i * PI / 40;
                    glVertex3f(cosf(a) * r, sinf(a) * r - 5, -50);
                }
            glEnd();
        }
        glEnable(GL_LIGHTING);
    }
}
