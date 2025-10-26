#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#ifdef _WIN32
#include <windows.h>
void usleep(unsigned long usec) {
    HANDLE timer;
    LARGE_INTEGER ft;
    ft.QuadPart = -(10LL * usec);

    timer = CreateWaitableTimer(NULL, TRUE, NULL);
    SetWaitableTimer(timer, &ft, 0, NULL, NULL, 0);
    WaitForSingleObject(timer, INFINITE);
    CloseHandle(timer);
}
#else
#include <unistd.h>
#endif

#define SCREEN_WIDTH 160
#define SCREEN_HEIGHT 44
#define BACKGROUND_CHAR '.'
#define DISTANCE_FROM_CAM 100
#define K1 40.0f
#define INCREMENT_SPEED 0.6f
#define ROTATION_SPEED_A 0.05f
#define ROTATION_SPEED_B 0.05f
#define ROTATION_SPEED_C 0.01f
#define FRAME_DELAY_MS 16 // ~60 FPS

float A = 0, B = 0, C = 0;
float zBuffer[SCREEN_WIDTH * SCREEN_HEIGHT];
char screenBuffer[SCREEN_WIDTH * SCREEN_HEIGHT];

typedef struct {
    float x, y, z;
} Vector3D;

typedef struct {
    char symbol;
    Vector3D (*getPoint)(float cubeX, float cubeY, float cubeWidth);
} CubeFace;

float calculateX(int i, int j, int k) {
    return j * sin(A) * sin(B) * cos(C) - k * cos(A) * sin(B) * cos(C) +
           j * cos(A) * sin(C) + k * sin(A) * sin(C) + i * cos(B) * cos(C);
}

float calculateY(int i, int j, int k) {
    return j * cos(A) * cos(C) + k * sin(A) * cos(C) -
           j * sin(A) * sin(B) * sin(C) + k * cos(A) * sin(B) * sin(C) -
           i * cos(B) * sin(C);
}

float calculateZ(int i, int j, int k) {
    return k * cos(A) * cos(B) - j * sin(A) * cos(B) + i * sin(B);
}

Vector3D frontFace(float cubeX, float cubeY, float cubeWidth) {
    return (Vector3D){cubeX, cubeY, -cubeWidth};
}

Vector3D backFace(float cubeX, float cubeY, float cubeWidth) {
    return (Vector3D){-cubeX, cubeY, cubeWidth};
}

Vector3D rightFace(float cubeX, float cubeY, float cubeWidth) {
    return (Vector3D){cubeWidth, cubeY, cubeX};
}

Vector3D leftFace(float cubeX, float cubeY, float cubeWidth) {
    return (Vector3D){-cubeWidth, cubeY, -cubeX};
}

Vector3D bottomFace(float cubeX, float cubeY, float cubeWidth) {
    return (Vector3D){cubeX, -cubeWidth, -cubeY};
}

Vector3D topFace(float cubeX, float cubeY, float cubeWidth) {
    return (Vector3D){cubeX, cubeWidth, cubeY};
}

CubeFace faces[] = {
    {'@', frontFace},
    {'$', rightFace},
    {'~', leftFace},
    {'#', backFace},
    {';', bottomFace},
    {'+', topFace}
};

void clearScreen() {
    printf("\x1b[2J");
}

void renderCube(float cubeWidth, float horizontalOffset) {
    for (float cubeX = -cubeWidth; cubeX < cubeWidth; cubeX += INCREMENT_SPEED) {
        for (float cubeY = -cubeWidth; cubeY < cubeWidth; cubeY += INCREMENT_SPEED) {
            for (int i = 0; i < 6; i++) {
                CubeFace face = faces[i];
                Vector3D point = face.getPoint(cubeX, cubeY, cubeWidth);

                float x = calculateX(point.x, point.y, point.z);
                float y = calculateY(point.x, point.y, point.z);
                float z = calculateZ(point.x, point.y, point.z) + DISTANCE_FROM_CAM;

                float ooz = 1.0f / z;
                int xp = (int)(SCREEN_WIDTH / 2 + horizontalOffset + K1 * ooz * x * 2);
                int yp = (int)(SCREEN_HEIGHT / 2 + K1 * ooz * y);

                int idx = xp + yp * SCREEN_WIDTH;
                if (idx >= 0 && idx < SCREEN_WIDTH * SCREEN_HEIGHT) {
                    if (ooz > zBuffer[idx]) {
                        zBuffer[idx] = ooz;
                        screenBuffer[idx] = face.symbol;
                    }
                }
            }
        }
    }
}

void renderScene() {
    memset(screenBuffer, BACKGROUND_CHAR, SCREEN_WIDTH * SCREEN_HEIGHT);
    memset(zBuffer, 0, SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(float));

    renderCube(20.0f, -2 * 20.0f);
}

void displayBuffer() {
    printf("\x1b[H");
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        putchar(i % SCREEN_WIDTH ? screenBuffer[i] : '\n');
    }
}

int main() {
    clearScreen();

    while (true) {
        renderScene();
        displayBuffer();

        A += ROTATION_SPEED_A;
        B += ROTATION_SPEED_B;
        C += ROTATION_SPEED_C;

        usleep(FRAME_DELAY_MS * 1000);
    }

    return 0;
}