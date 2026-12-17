#include <stdio.h>
#include "raylib.h"

#define create_texture_path(name) const char* path_to_##name = "C:/Users/kucer/CLionProjects/checkers_with_raylib/assets/" #name ".png"

create_texture_path(black_checker);
create_texture_path(white_checker);
create_texture_path(dark_cell);
create_texture_path(light_cell);
create_texture_path(green_cell);

// Color hint = {255, 255, 0, 0}; TODO: create hint on click

const int screen_width = 800;
const int screen_height = 800;

#define CELL_WIDTH 100

typedef enum {
    NO_CHECKER = 0,
    WHITE_CHECKER = 1,
    BLACK_CHECKER = 2,
} Checker;

typedef struct {
    Rectangle rect;
    Texture2D* cell_texture;
    Checker checker;
} Cell;

int main(void) {
    InitWindow(screen_width, screen_height, "Checkers");

    SetTargetFPS(60);

    RenderTexture2D render = LoadRenderTexture(screen_width, screen_height);

    Texture2D black_checker = LoadTexture(path_to_black_checker);
    Texture2D white_checker = LoadTexture(path_to_white_checker);
    Texture2D dark_cell = LoadTexture(path_to_dark_cell);
    Texture2D light_cell = LoadTexture(path_to_light_cell);
    Texture2D green_cell = LoadTexture(path_to_green_cell);

    Cell board[screen_height / CELL_WIDTH][screen_width / CELL_WIDTH];

    for (size_t y = 0; y < screen_height / CELL_WIDTH; y++) {
        for (size_t x = 0; x < screen_width / CELL_WIDTH; x++) {
            int is_white_cell = ((x % 2 == 0) && (y % 2 == 0)) || ((x % 2 != 0) && (y % 2 != 0));

            board[y][x] = (Cell) {
                .rect = (Rectangle) {.x = x * CELL_WIDTH, .y = y * CELL_WIDTH, .width = CELL_WIDTH, .height = CELL_WIDTH},
                .cell_texture = is_white_cell ? &light_cell : &dark_cell,
                .checker = NO_CHECKER
            };

            Cell* cell = &board[y][x];

            if (!is_white_cell) {
                if (y <= 2)
                    cell->checker = BLACK_CHECKER;
                else if (y > 4)
                    cell->checker = WHITE_CHECKER;
            }
        }
    }

    Vector2 last_mouse_pos = {-1, -1};
    Texture2D* last_texture = NULL;

    while (!WindowShouldClose()) {
        BeginTextureMode(render);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse_pos = GetMousePosition();

            int mouse_x = (int) mouse_pos.x / 100;
            int mouse_y = (int) mouse_pos.y / 100;

            if (last_mouse_pos.x == -1 && last_mouse_pos.y == -1 && last_texture == NULL) {
                last_texture = board[mouse_y][mouse_x].cell_texture;
                board[mouse_y][mouse_x].cell_texture = &green_cell;
                last_mouse_pos = mouse_pos;
            } else {
                Texture2D* dop_last_texture = board[mouse_y][mouse_x].cell_texture;
                board[mouse_y][mouse_x].cell_texture = &green_cell;
                board[(int) last_mouse_pos.y / 100][(int) last_mouse_pos.x / 100].cell_texture = last_texture;
                last_texture = dop_last_texture;
                last_mouse_pos = mouse_pos;
            }
        }

        ClearBackground(WHITE);

        for (size_t y = 0; y < screen_height; y += CELL_WIDTH) {
            for (size_t x = 0; x < screen_width; x += CELL_WIDTH) {
                Cell cell = board[y / CELL_WIDTH][x / CELL_WIDTH];

                DrawTexturePro(*cell.cell_texture,
                        (Rectangle) {0, 0, cell.cell_texture->width, cell.cell_texture->height},
                        (Rectangle) {x, y, CELL_WIDTH, CELL_WIDTH},
                            (Vector2) {0, 0},
                            0.0f,
                            WHITE);

                switch (cell.checker) {
                    case WHITE_CHECKER:
                        DrawTexturePro(white_checker,
                            (Rectangle) {0, 0, white_checker.width, white_checker.height},
                            (Rectangle) {x, y, CELL_WIDTH, CELL_WIDTH},
                            (Vector2) {0, 0},
                            0.0f,
                            WHITE); break;
                    case BLACK_CHECKER:
                        DrawTexturePro(black_checker,
                            (Rectangle) {0, 0, black_checker.width, black_checker.height},
                            (Rectangle) {x, y, CELL_WIDTH, CELL_WIDTH},
                            (Vector2) {0, 0},
                            0.0f,
                            WHITE); break;
                    case NO_CHECKER:
                    default: ;
                }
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
    UnloadTexture(light_cell);
    UnloadTexture(black_checker);
    UnloadTexture(white_checker);

    return 0;
}
