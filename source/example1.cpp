#include <stdio.h>
#include <math.h>
#include <algorithm>
#include "core/engine_renderer.hpp"

#define CUBE_SIZE 50.0f
#define SCREEN_W 320
#define SCREEN_H 240

struct Vec3 { float x, y, z; };
struct Vec2 { int x, y; };

Vec3 cube_vertices[8] = {
    {-1,-1,-1}, {1,-1,-1}, {1,1,-1}, {-1,1,-1},
    {-1,-1,1}, {1,-1,1}, {1,1,1}, {-1,1,1}
};

int cube_faces[6][4] = {
    {0,1,2,3},
    {4,5,6,7},
    {0,1,5,4},
    {2,3,7,6},
    {0,3,7,4},
    {1,2,6,5}
};

// Colors per face
const char* face_colors[6] = {
    "#c0c0c0ff", "#919191ff", "#8a8a8aff", "#5c5c5cff", "#494949ff", "#3f3f3fff"
};

float angleX = 0.0f;
float angleY = 0.0f;

void project(Vec3 v, int& x, int& y, float angleX, float angleY) {
    float cosx = cosf(angleX), sinx = sinf(angleX);
    float cosy = cosf(angleY), siny = sinf(angleY);

    float ry = v.y * cosx - v.z * sinx;
    float rz = v.y * sinx + v.z * cosx;
    float rx = v.x * cosy - rz * siny;
    rz       = v.x * siny + rz * cosy;

    rz += 200.0f;

    float fov = 200.0f;
    x = (int)(rx * fov / rz + static_cast<float>(SCREEN_W)/2);
    y = (int)(ry * fov / rz + static_cast<float>(SCREEN_H)/2);
}

void fill_quad(Vec2 pts[4], char* hex) {
    int minY = std::min({pts[0].y, pts[1].y, pts[2].y, pts[3].y});
    int maxY = std::max({pts[0].y, pts[1].y, pts[2].y, pts[3].y});

    for (int y = minY; y <= maxY; y++) {
        int minX = SCREEN_W, maxX = 0;
        for (int i = 0; i < 4; i++) {
            int j = (i + 1) % 4;
            int y0 = pts[i].y, y1 = pts[j].y;
            int x0 = pts[i].x, x1 = pts[j].x;
            if ((y0 <= y && y <= y1) || (y1 <= y && y <= y0)) {
                float t = (y - y0) / float(y1 - y0 + 0.0001f);
                int xint = (int)(x0 + t*(x1 - x0));
                if (xint < minX) minX = xint;
                if (xint > maxX) maxX = xint;
            }
        }
        for (int x = minX; x <= maxX; x++) draw_pixel(x, y, hex);
    }
}
extern "C" void core_load_rom(const char* filepath) {
    { /* No need for ROM */ }
}
extern "C" void core_start() {
    printf("[LOG] Solid Cube started\n");
    fflush(stdout);
}

extern "C" void core_update() {
    clear_screen((char*)"#000000");

    Vec2 projected[8];
    float avgZ[6];

    for (int i=0; i<8; i++) {
        Vec3 v = cube_vertices[i];
        v.x *= CUBE_SIZE; v.y *= CUBE_SIZE; v.z *= CUBE_SIZE;
        project(v, projected[i].x, projected[i].y, angleX, angleY);
    }

    for (int i=0; i<6; i++) {
        avgZ[i] = 0;
        for (int j=0; j<4; j++) {
            Vec3 v = cube_vertices[cube_faces[i][j]];
            float cosx = cosf(angleX), sinx = sinf(angleX);
            float cosy = cosf(angleY), siny = sinf(angleY);
            float ry = v.y * cosx - v.z * sinx;
            float rz = v.y * sinx + v.z * cosx;
            float rx = v.x * cosy - rz * siny;
            rz       = v.x * siny + rz * cosy;
            rz += 200.0f;
            avgZ[i] += rz;
        }
        avgZ[i] /= 4.0f;
    }

    for (int pass=0; pass<6; pass++) {
        int farthest = -1; float maxZ = -1e9;
        for (int i=0; i<6; i++) {
            if (avgZ[i] > maxZ) { maxZ = avgZ[i]; farthest = i; }
        }
        if (farthest == -1) break;

        Vec2 pts[4];
        for (int j=0; j<4; j++) pts[j] = projected[cube_faces[farthest][j]];
        fill_quad(pts, (char*)face_colors[farthest]);
        avgZ[farthest] = -1e9;
    }

    angleX += 0.02f;
    angleY += 0.03f;
}

extern "C" void core_stop() {
    printf("[LOG] Solid Cube stopped\n");
}
