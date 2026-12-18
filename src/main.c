#include <stdio.h>
#include "raylib.h"
#include "raymath.h"
#include "CubeLogic.h"
#include "CubieMesh.h"


// Green = Front, Orange = Left, Blue = Back, Red = Right, White = Top, Yellow = Bottom
const Color colors[FACECOUNT] = { GREEN, ORANGE, BLUE, RED, WHITE, YELLOW };

typedef struct {
    Model model;
    Vector3 position;
    Color colors[FACECOUNT];
} Cubie;

int main(void) {
    const int screenWidth = 1000;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "raylib basic window");
    Camera camera = { 0 };
    camera.position = (Vector3){ 0.0f, 0.0f, 10.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Cubie cubies[CUBIECOUNT] = {0};
    int cubieIndex = 0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            for (int z = -1; z <= 1; z++) {
                Cubie* cubie = &cubies[cubieIndex];
                cubie->colors[FRONTF]  = (z == 1)  ? colors[FRONTF]  : BLACK;
                cubie->colors[LEFTF]   = (x == -1) ? colors[LEFTF]   : BLACK;
                cubie->colors[BACKF]   = (z == -1) ? colors[BACKF]   : BLACK;
                cubie->colors[RIGHTF]  = (x == 1)  ? colors[RIGHTF]  : BLACK;
                cubie->colors[TOPF]    = (y == 1)  ? colors[TOPF]    : BLACK;
                cubie->colors[BOTTOMF] = (y == -1) ? colors[BOTTOMF] : BLACK;
                cubie->model = LoadModelFromMesh(GenerateCubieMesh(cubie->colors));
                cubie->position.x = x;
                cubie->position.y = y;
                cubie->position.z = z;
                cubieIndex++;
            }
        }
    }

    float sensitivity = 0.2f;
    Vector3 position = { -1.0f, -1.0f, -1.0f };
    DisableCursor();
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        double t0 = GetTime();
        UpdateCamera(&camera, CAMERA_THIRD_PERSON);
        /*if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Vector2 delta = GetMouseDelta();
            UpdateCameraPro(&camera, (Vector3){ 0.0f, 0.0f, 0.0f }, (Vector3){ delta.x * sensitivity, delta.y * sensitivity, 0.0f }, 0.0f);
        }*/

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);
        for (int i = 0; i < CUBIECOUNT; i++) {
            DrawModel(cubies[i].model, cubies[i].position, 1.0f, WHITE);
        }
        EndMode3D();
        EndDrawing();
        DrawFPS(10, 10);
    }
   
    for (int i = 0; i < CUBIECOUNT; i++) {
        UnloadModel(cubies[i].model);
    }

    CloseWindow();
    return 0;
}