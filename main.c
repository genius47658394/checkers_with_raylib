#include <stdio.h>
#include "raylib.h"

#define create_texture_path(name) const char* path_to_##name = "C:/Users/kucer/CLionProjects/checkers_with_raylib/assets/" #name ".png"

create_texture_path(black_checker);
create_texture_path(white_checker);
create_texture_path(dark_cell);
create_texture_path(light_cell);

// Color hint = {255, 255, 0, 0}; TODO: create hint on click


const int screen_width = 800;
const int screen_height = 800;

#define CELL_WIDTH 100

typedef struct {
    Rectangle rect;
    Texture2D* texture;
} Cell;

int main(void) {
    InitWindow(screen_width, screen_height, "Checkers");

    SetTargetFPS(60);

    RenderTexture2D render = LoadRenderTexture(screen_width, screen_height);

    Texture2D black_checker = LoadTexture(path_to_black_checker);
    Texture2D white_checker = LoadTexture(path_to_white_checker);
    Texture2D dark_cell = LoadTexture(path_to_dark_cell);
    Texture2D white_cell = LoadTexture(path_to_light_cell);

    Cell board[screen_height / CELL_WIDTH][screen_width / CELL_WIDTH];

    for (size_t y = 0; y < screen_height / CELL_WIDTH; y++) {
        for (size_t x = 0; x < screen_width / CELL_WIDTH; x++) {
            board[y][x] = (Cell) {.rect = (Rectangle) {.x = x, .y = y, .width = CELL_WIDTH, .height = CELL_WIDTH},
                .texture = ((x % 2 == 0) && (y % 2 == 0)) || ((x % 2 != 0) && (y % 2 != 0)) ? &white_cell : &dark_cell};
        }
    }

    while (!WindowShouldClose()) {
        BeginTextureMode(render);

        ClearBackground(WHITE);

        for (size_t y = 0; y < screen_height; y += CELL_WIDTH) {
            for (size_t x = 0; x < screen_width; x += CELL_WIDTH) {
                Cell cell = board[y / CELL_WIDTH][x / CELL_WIDTH];
                DrawTexturePro(*cell.texture,
                        (Rectangle) {0, 0, cell.texture->width, cell.texture->height},
                        (Rectangle) {x, y, CELL_WIDTH, CELL_WIDTH},
                            (Vector2) {0, 0},
                            0.0f,
                            WHITE);
            }
        }

        EndTextureMode();


        BeginDrawing();

        ClearBackground(BLACK);

        DrawTexturePro(render.texture,
            (Rectangle){0.0f, 0.0f, (float)render.texture.width, (float)-render.texture.height},
            (Rectangle){0, 0, (float)render.texture.width, (float)render.texture.height},
            (Vector2){ 0, 0 },0.0f, WHITE);

        EndDrawing();
    }

    CloseWindow();

    UnloadTexture(dark_cell);
    UnloadTexture(white_cell);
    UnloadTexture(black_checker);
    UnloadTexture(white_checker);

    return 0;
}
