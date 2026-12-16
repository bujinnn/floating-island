#pragma once
// Тоглоомын төлөв ба логик
#include "graphics.h"

const float ISLAND_R = 20, POND_X = 7, POND_Z = 5, POND_R = 5;
const int CRYSTALS = 8, BUGS = 5, TORCHES = 3, APPLES = 5, STARS = 5, ISLE_N = 6, FISHES = 6, GOAL_FISH = 3;
struct Isle { float x, y, z, r; };
// 0: гол арал, 1: эрдэнэс, 2: эрвээхэй, 3: бамбар
const Isle ISLES[ISLE_N] = { {0,0,0,ISLAND_R}, {40,3,0,9}, {0,5,-42,10}, {-38,-2,0,8}, {30,6,-32,8}, {-30,4,28,9} };
const float TORCH[TORCHES][2] = { {-42,-4}, {-42,4}, {-34,-5} };

// (x,z) цэг дээр газар эсвэл гүүр байвал өндрийг h-д буцаана
inline bool ground(float x, float z, float& h) {
    for (const Isle& a : ISLES)
        if (hypotf(x - a.x, z - a.z) < a.r - .4f) { h = a.y; return true; }
    for (int i = 1; i < ISLE_N; i++) {
        const Isle& b = ISLES[i];
        float d = hypotf(b.x, b.z), s = (x * b.x + z * b.z) / d, side = fabsf(x * b.z - z * b.x) / d;
        if (side < 1.2f && s > ISLAND_R - 1 && s < d - b.r + 1) {
            float k = (s - ISLAND_R + .4f) / (d - b.r - ISLAND_R + .8f);
            h = b.y * (k < 0 ? 0 : k > 1 ? 1 : k);
            return true;
        }
    }
    return false;
}

enum Fishing { IDLE, WAITING, BITE };

struct Game {
    float px = 0, py = 0, pz = 8, vy = 0, heading = 180, walk = 0, swing = 0;
    float yaw = 0, pitch = 0.45f, dist = 11;   // камер
    float t = 0, timer = 0, msgTime = 6;
    float cx[CRYSTALS], cz[CRYSTALS];
    bool taken[CRYSTALS] = {}, night = false;
    int crystals = 0, fish = 0, bugs = 0, torches = 0;
    bool bugTaken[BUGS] = {}, lit[TORCHES] = {}, won = false;
    bool apple[APPLES] = {}, star[STARS] = {};
    int apples = 0, stars = 0, screen = 0, card = 0, seen = 0;
    int jumps = 0;
    bool sprint = false;
    float clock = 0; // 0 title, 1 play, 2 mission, 3 party
    Fishing state = IDLE;
    const wchar_t* msg = L"Collect the treasures and become the island hero!";
};
static Game g;

inline void say(const wchar_t* m) { g.msg = m; g.msgTime = 3; }

inline void resetGame() {
    g = Game();
    const float c[CRYSTALS][2] = { {-12,-3},{-2,-13},{36,5},{44,-4},{-6,-45},{6,-38},{-38,0},{-33,4} };
    for (int i = 0; i < CRYSTALS; i++) { g.cx[i] = c[i][0]; g.cz[i] = c[i][1]; }
}

inline void bugPos(int i, float& x, float& y, float& z) {
    float a = g.t * (.35f + i * .07f) + i * 1.3f, r = 2.5f + i * 1.2f;
    x = ISLES[2].x + cosf(a) * r;
    z = ISLES[2].z + sinf(a) * r;
    y = ISLES[2].y + 1.6f + sinf(g.t * 3 + i) * .5f;
}

// Алма (арал 4) ба од (арал 5)
inline void itemPos(int isle, int i, float& x, float& y, float& z) {
    float a = i * 2 * PI / 5 + .5f;
    x = ISLES[isle].x + cosf(a) * 4;
    z = ISLES[isle].z + sinf(a) * 4;
    y = ISLES[isle].y + (isle == 4 ? 1.2f : 3.6f);
}

inline bool questsDone() {
    return g.crystals == CRYSTALS && g.fish >= GOAL_FISH && g.bugs == BUGS && g.torches == TORCHES && g.apples == APPLES && g.stars == STARS;
}

// ойрхон эд зүйлийг E дарж авах; take=false бол зөвхөн шалгана
inline bool grab(bool take) {
    float x, y, z;
    for (int i = 0; i < CRYSTALS; i++)
        if (!g.taken[i] && hypotf(g.px - g.cx[i], g.pz - g.cz[i]) < 3.5f) {
            if (take) { g.taken[i] = true; g.crystals++; say(L"You got a crystal!"); }
            return true;
        }
    for (int i = 0; i < APPLES; i++) {
        itemPos(4, i, x, y, z);
        if (!g.apple[i] && hypotf(g.px - x, g.pz - z) < 3.5f) {
            if (take) { g.apple[i] = true; g.apples++; say(L"Yummy apple!"); }
            return true;
        }
    }
    for (int i = 0; i < BUGS; i++) {
        bugPos(i, x, y, z);
        if (!g.bugTaken[i] && hypotf(g.px - x, g.pz - z) < 3) {
            if (take) { g.bugTaken[i] = true; g.bugs++; say(L"You caught a butterfly!"); }
            return true;
        }
    }
    return false;
}

inline void pressUse() {
    if (grab(true)) return;
    for (int i = 0; i < TORCHES; i++)
        if (!g.lit[i] && hypotf(g.px - TORCH[i][0], g.pz - TORCH[i][1]) < 2) {
            g.lit[i] = true; g.torches++; say(L"You lit a torch!"); return;
        }
    if (hypotf(g.px - ISLES[1].x, g.pz - ISLES[1].z) < 3) {
        if (questsDone()) { g.won = true; say(L"The chest opened. A rainbow!"); }
        else say(L"The chest is locked. Finish all missions.");
    }
}

inline bool nearPond() { return hypotf(g.px - POND_X, g.pz - POND_Z) < POND_R + 2; }

inline void pressFish() {
    if (g.state == IDLE) {
        if (!nearPond()) { say(L"Go closer to the pond."); return; }
        g.heading = atan2f(POND_X - g.px, POND_Z - g.pz) * 180 / PI;
        g.state = WAITING;
        g.timer = 2 + rand() % 30 / 10.f;
        say(L"Line is in the water. Wait...");
    } else {
        if (g.state == BITE) { g.fish++; say(L"You caught a fish!"); }
        else say(L"Too early!");
        g.state = IDLE;
    }
}

// fwd, side: -1..1
inline void update(float dt, float fwd, float side) {
    g.t += dt;
    g.clock += dt;
    g.msgTime -= dt;
    float dx = -sinf(g.yaw) * fwd + cosf(g.yaw) * side;
    float dz = -cosf(g.yaw) * fwd - sinf(g.yaw) * side;
    float len = hypotf(dx, dz);
    if (len > 0) {
        float nx = g.px + dx / len * (g.sprint ? 12 : 7) * dt, nz = g.pz + dz / len * (g.sprint ? 12 : 7) * dt, h;
        if (ground(nx, nz, h) && h <= g.py + .6f) { g.px = nx; g.pz = nz; }
        g.heading = atan2f(dx, dz) * 180 / PI;
        g.walk += dt * 10;
        g.state = IDLE;
    }
    g.swing = len > 0 ? sinf(g.walk) * 40 : 0;

    // Мөргөлдөөн: арлын ирмэг ба цөөрөм
    float ox = g.px - POND_X, oz = g.pz - POND_Z, d = hypotf(ox, oz);
    if (d < POND_R + .5f && d > 0 && g.py < .5f) {
        g.px = POND_X + ox / d * (POND_R + .5f);
        g.pz = POND_Z + oz / d * (POND_R + .5f);
    }
    // Үсрэлт (таталцал)
    g.vy -= 20 * dt;
    g.py += g.vy * dt;
    float h = 0;
    ground(g.px, g.pz, h);
    if (g.vy <= 0 && g.py < h + .3f) { g.py = h; g.vy = 0; }
    for (int i = 0; i < BUGS; i++) {
        float x, y, z;
        bugPos(i, x, y, z);
        if (!g.bugTaken[i] && hypotf(g.px - x, g.pz - z) < 1.2f && fabsf(g.py + 1.5f - y) < 1.3f) {
            g.bugTaken[i] = true; g.bugs++; say(L"You caught a butterfly!");
        }
    }

    for (int i = 0; i < CRYSTALS; i++)
        if (!g.taken[i] && hypotf(g.px - g.cx[i], g.pz - g.cz[i]) < 1.7f) {
            g.taken[i] = true;
            g.crystals++;
            say(L"You got a crystal!");
        }

    for (int i = 0; i < 5; i++) {
        float x, y, z;
        itemPos(4, i, x, y, z);
        if (!g.apple[i] && hypotf(g.px - x, g.pz - z) < 1.7f) { g.apple[i] = true; g.apples++; say(L"Yummy apple!"); }
        itemPos(5, i, x, y, z);
        if (!g.star[i] && hypotf(g.px - x, g.pz - z) < 1.2f && fabsf(g.py + 1.5f - y) < 1.3f) {
            g.star[i] = true; g.stars++; say(L"You caught a star!");
        }
    }
    if (g.state != IDLE && (g.timer -= dt) <= 0) {
        if (g.state == WAITING) { g.state = BITE; g.timer = 1.2f; say(L"BITE! Press F now!"); }
        else { g.state = IDLE; say(L"The fish got away."); }
    }
}
