#pragma once
// Текстур болон 3D загварууд
#define NOMINMAX
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include <cstdlib>

const float PI = 3.14159265f;
static GLuint texGrass, texRock, texWood;
static GLUquadric* quad;

// Процедурын (кодоор үүсгэсэн) шуугиант текстур
inline GLuint makeTexture(int r, int g, int b, bool stripes) {
    static unsigned char p[256][256][3];
    for (int y = 0; y < 256; y++)
        for (int x = 0; x < 256; x++) {
            int n = rand() % 40 - 20 + (stripes && (x / 16) % 2 ? -30 : 0);
            int c[3] = { r + n, g + n, b + n };
            for (int k = 0; k < 3; k++)
                p[y][x][k] = (unsigned char)(c[k] < 0 ? 0 : c[k] > 255 ? 255 : c[k]);
        }
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, 3, 256, 256, GL_RGB, GL_UNSIGNED_BYTE, p);
    return id;
}

inline void initGraphics() {
    texGrass = makeTexture(150, 200, 50, false);
    texRock = makeTexture(155, 90, 115, false);
    texWood = makeTexture(140, 95, 50, true);
    quad = gluNewQuadric();
}

// Бөмбөрцгийг нэг л удаа үүсгэж (display list), дахин ашиглана.
// Жижиг зүйлд цөөн гурвалжин хангалттай.
inline void sphere(float x, float y, float z, float sx, float sy, float sz) {
    static GLuint list[3];
    if (!list[0]) {
        const int slices[3] = { 8, 14, 24 };
        GLuint first = glGenLists(3);
        for (int i = 0; i < 3; i++) {
            list[i] = first + i;
            glNewList(list[i], GL_COMPILE);
            gluSphere(quad, 1, slices[i], slices[i] * 3 / 4);
            glEndList();
        }
    }
    float big = sx > sy ? sx : sy;
    if (sz > big) big = sz;
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glCallList(list[big < .35f ? 0 : big < 1.2f ? 1 : 2]);
    glPopMatrix();
}

inline void box(float sx, float sy, float sz) {
    static const int f[6][4] = { {4,5,7,6},{1,0,2,3},{5,1,3,7},{0,4,6,2},{6,7,3,2},{0,1,5,4} };
    static const float n[6][3] = { {0,0,1},{0,0,-1},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0} };
    glBegin(GL_QUADS);
    for (int i = 0; i < 6; i++) {
        glNormal3fv(n[i]);
        for (int j = 0; j < 4; j++) {
            int v = f[i][j];
            glVertex3f((v & 1 ? .5f : -.5f) * sx, (v & 2 ? .5f : -.5f) * sy, (v & 4 ? .5f : -.5f) * sz);
        }
    }
    glEnd();
}

inline void drawIsland(float R) {
    glEnable(GL_TEXTURE_2D);
    glColor3f(1, 1, 1);
    // Зүлэгтэй дээд гадаргуу
    glBindTexture(GL_TEXTURE_2D, texGrass);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(0, 0, 0);
    for (int i = 0; i <= 48; i++) {
        float a = i * 2 * PI / 48, x = cosf(a) * R, z = sinf(a) * R;
        glTexCoord2f(x / 4, z / 4); glVertex3f(x, 0, z);
    }
    glEnd();
    // Доош шовгорсон хадан ёроол
    glBindTexture(GL_TEXTURE_2D, texRock);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 48; i++) {
        float a = i * 2 * PI / 48, b = (i + 1) * 2 * PI / 48, m = (a + b) / 2;
        float depth = -13.0f - (i % 5) * 1.3f;
        glNormal3f(cosf(m), -0.6f, sinf(m));
        glTexCoord2f(i / 4.f, 0); glVertex3f(cosf(a) * R, 0, sinf(a) * R);
        glTexCoord2f((i + 1) / 4.f, 0); glVertex3f(cosf(b) * R, 0, sinf(b) * R);
        glTexCoord2f(i / 4.f, 4); glVertex3f(0, depth, 0);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

inline void drawTree(float x, float z, float t) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texWood);
    gluQuadricTexture(quad, GL_TRUE);
    glColor3f(1, 1, 1);
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    gluCylinder(quad, .4, .25, 2.5, 12, 1);
    glPopMatrix();
    gluQuadricTexture(quad, GL_FALSE);
    glDisable(GL_TEXTURE_2D);
    glTranslatef(0, 2.5f, 0);
    glRotatef(sinf(t + x) * 3, 0, 0, 1);   // салхинд найгах
    glColor3f(.15f, .55f, .2f);
    sphere(0, .6f, 0, 1.5f, 1.3f, 1.5f);
    sphere(0, 1.7f, 0, 1, 1, 1);
    glPopMatrix();
}

// Дүр: шаталсан (hierarchical) хувиргалт
inline void drawPlayer(float x, float y, float z, float heading, float swing, bool fishing) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(heading, 0, 1, 0);
    glScalef(1.4f, 1.4f, 1.4f);
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();                       // хөл
        glTranslatef(s * .2f, .8f, 0);
        glRotatef(s * swing, 1, 0, 0);
        glTranslatef(0, -.4f, 0);
        glColor3f(.2f, .2f, .4f); box(.25f, .8f, .25f);
        glPopMatrix();
        glPushMatrix();                       // гар
        glTranslatef(s * .5f, 1.6f, 0);
        glRotatef(fishing && s > 0 ? -70 : -s * swing, 1, 0, 0);
        glTranslatef(0, -.35f, 0);
        glColor3f(.95f, .75f, .6f); box(.2f, .7f, .2f);
        glPopMatrix();
    }
    glColor3f(.85f, .25f, .2f);
    glPushMatrix(); glTranslatef(0, 1.25f, 0); box(.75f, .9f, .45f); glPopMatrix();
    glColor3f(.95f, .75f, .6f); sphere(0, 2.05f, 0, .35f, .35f, .35f);
    glColor3f(.1f, .1f, .1f);
    sphere(-.12f, 2.1f, .31f, .05f, .05f, .05f);
    sphere(.12f, 2.1f, .31f, .05f, .05f, .05f);
    glColor3f(.25f, .13f, .05f); sphere(0, 2.14f, -.07f, .38f, .34f, .36f);   // үс
    glColor3f(.1f, .35f, .95f); sphere(0, 2.36f, 0, .36f, .17f, .36f);          // малгай
    sphere(0, 2.32f, .33f, .24f, .04f, .22f);
    glColor3f(.7f, .15f, .15f); sphere(0, 1.92f, .31f, .12f, .035f, .05f);      // инээмсэглэл
    glColor3f(.1f, .65f, .25f); sphere(0, 1.3f, -.33f, .3f, .38f, .18f);        // үүргэвч
    if (fishing) {                            // уурга
        glColor3f(.5f, .3f, .1f);
        glLineWidth(4);
        glBegin(GL_LINES); glVertex3f(.5f, 1.35f, .6f); glVertex3f(.5f, 2.3f, 2); glEnd();
    }
    glPopMatrix();
}

inline void drawFish(float x, float y, float z, float heading, float t) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(heading, 0, 1, 0);
    glColor3f(1, .5f, .1f);
    sphere(0, 0, 0, .15f, .12f, .4f);
    glTranslatef(0, 0, -.35f);
    glRotatef(sinf(t * 10) * 30, 0, 1, 0);   // сүүлээ сэлбэх
    glBegin(GL_TRIANGLES);
    glNormal3f(1, 0, 0);
    glVertex3f(0, 0, 0); glVertex3f(0, .18f, -.3f); glVertex3f(0, -.18f, -.3f);
    glEnd();
    glPopMatrix();
}

inline void drawCrystal(float x, float z, float t) {
    glPushMatrix();
    glTranslatef(x, 1 + sinf(t * 2 + x) * .25f, z);
    glRotatef(t * 60, 0, 1, 0);
    GLfloat glow[] = { .1f, .35f, .45f, 1 }, none[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glow);
    glColor3f(.3f, .9f, 1);
    const float v[5][2] = { {.35f,0},{0,.35f},{-.35f,0},{0,-.35f},{.35f,0} };
    for (int s = -1; s <= 1; s += 2) {
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < 4; i++) {
            glNormal3f(v[i][0] + v[i + 1][0], s * .25f, v[i][1] + v[i + 1][1]);
            glVertex3f(0, s * .6f, 0);
            glVertex3f(v[i][0], 0, v[i][1]);
            glVertex3f(v[i + 1][0], 0, v[i + 1][1]);
        }
        glEnd();
    }
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);
    glPopMatrix();
}

inline void drawWater(float cx, float cz, float r, float t) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(.15f, .5f, .9f, .55f);
    for (int k = 0; k < 8; k++) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 40; i++) {
            float a = i * 2 * PI / 40;
            for (int e = 0; e < 2; e++) {
                float d = r * (k + e) / 8;
                float w = sinf(d * 3 - t * 3);
                glNormal3f(-cosf(a) * w * .2f, 1, -sinf(a) * w * .2f);
                glVertex3f(cx + cosf(a) * d, .3f + w * .04f, cz + sinf(a) * d);
            }
        }
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
