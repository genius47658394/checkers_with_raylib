#include <stdio.h>
#include "raylib.h"

#define create_texture_path(name) \
    const char* path_to_##name = "C:/Users/kucer/CLionProjects/checkers_with_raylib/assets/" #name ".png"

create_texture_path(black_checker);
create_texture_path(white_checker);
create_texture_path(dark_cell);
create_texture_path(light_cell);
create_texture_path(green_cell);

const int screen_width = 800;
const int screen_height = 800;

#define CELL_WIDTH 100

typedef enum {
    LIGHT = 0,
    DARK = 1,
    GREEN_ = 2,
} CellColor;

typedef enum {
    WHITE_CHECKER = 0,
    BLACK_CHECKER = 1,
    NO_CHECKER = 2,
} Checker;

typedef struct {
    Rectangle rect;
    CellColor cell_color;
    Checker checker;
    int is_selected;
} Cell;

void init_board(Cell board[8][8]) {
    for (size_t y = 0; y < screen_height / CELL_WIDTH; y++) {
        for (size_t x = 0; x < screen_width / CELL_WIDTH; x++) {
            int is_white_cell = ((x % 2 == 0) && (y % 2 == 0)) || ((x % 2 != 0) && (y % 2 != 0));

            board[y][x] = (Cell) {
                .rect = (Rectangle) {
                    .x = (float) x * CELL_WIDTH,
                    .y = (float) y * CELL_WIDTH,
                    .width = CELL_WIDTH,
                    .height = CELL_WIDTH
                },
                .cell_color = is_white_cell ? LIGHT : DARK,
                .checker = NO_CHECKER,
                .is_selected = 0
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
}

// call this function only inside the "Begin and End" Draw mode
void draw_board(Cell board[8][8], Texture2D cell_textures[3], Texture2D checker_textures[2]) {
    for (size_t y = 0; y < screen_height; y += CELL_WIDTH) {
        for (size_t x = 0; x < screen_width; x += CELL_WIDTH) {
            Cell cell = board[y / CELL_WIDTH][x / CELL_WIDTH];

            Texture2D* cell_texture = &cell_textures[cell.cell_color];

            DrawTexturePro(*cell_texture,
                    (Rectangle) {0, 0, (float) cell_texture->width, (float) cell_texture->height},
                    (Rectangle) {(float) x, (float) y, CELL_WIDTH, CELL_WIDTH},
                        (Vector2) {0, 0},
                        0.0f,
                        WHITE);

            if (cell.checker != NO_CHECKER) {
                Texture2D* checker_texture = &checker_textures[cell.checker];

                DrawTexturePro(*checker_texture,
                (Rectangle) {0, 0, (float) checker_texture->width, (float) checker_texture->height},
                (Rectangle) {(float) x, (float) y, CELL_WIDTH, CELL_WIDTH},
                    (Vector2) {0, 0},
                    0.0f,
                    WHITE);
            }
        }
    }
}

int is_rectangle_equal(Rectangle rect1, Rectangle rect2) {
    return  rect1.x == rect2.x &&
            rect1.y == rect2.y &&
            rect1.width == rect2.width &&
            rect1.height == rect2.height;
}

void validate_rectangle(Rectangle* rect) {
    if (rect->x < 0 || rect->x > (float) screen_width) rect->x = -1;
    if (rect->y < 0 || rect->y > (float) screen_height) rect->y = -1;
}

// checking is chosen checker can go to move cell
int is_valid_move(Cell* chosen_cell, Cell* move_cell, int is_white_move) {
    Rectangle left = {
        .x = chosen_cell->rect.x - CELL_WIDTH,
        .y = is_white_move ? chosen_cell->rect.y - CELL_WIDTH : chosen_cell->rect.y + CELL_WIDTH,
        .width = CELL_WIDTH,
        .height = CELL_WIDTH
    };

    validate_rectangle(&left);

    Rectangle right = {
        .x = chosen_cell->rect.x + CELL_WIDTH,
        .y = is_white_move ? chosen_cell->rect.y - CELL_WIDTH : chosen_cell->rect.y + CELL_WIDTH,
        .width = CELL_WIDTH,
        .height = CELL_WIDTH
    };

    validate_rectangle(&right);

    return is_rectangle_equal(left, move_cell->rect) ||
        is_rectangle_equal(right, move_cell->rect);
}

// checking is chosen checker can capture on this cell
int is_valid_capture(Cell* cell, Cell* move_cell, int is_white_move) {
    return 0;
}

int main(void) {
    InitWindow(screen_width, screen_height, "Checkers");

    SetTargetFPS(60);

    RenderTexture2D render = LoadRenderTexture(screen_width, screen_height);

    Texture2D black_checker = LoadTexture(path_to_black_checker);
    Texture2D white_checker = LoadTexture(path_to_white_checker);
    Texture2D dark_cell = LoadTexture(path_to_dark_cell);
    Texture2D light_cell = LoadTexture(path_to_light_cell);
    Texture2D green_cell = LoadTexture(path_to_green_cell);

    Texture2D cell_textures[] = {light_cell, dark_cell, green_cell};
    Texture2D checker_textures[] = {white_checker, black_checker};

    Cell board[screen_height / CELL_WIDTH][screen_width / CELL_WIDTH];

    init_board(board);

    Cell* chosen_checker_cell = NULL;
    Cell* last_chosen_cell = NULL;
    Cell* move_cell = NULL;
    int is_white_move = 1;

    while (!WindowShouldClose()) {
        BeginTextureMode(render);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse_pos = GetMousePosition();

            int mouse_x = (int) mouse_pos.x / CELL_WIDTH;
            int mouse_y = (int) mouse_pos.y / CELL_WIDTH;

            int is_white_cell =
                ((mouse_x % 2 == 0) && (mouse_y % 2 == 0)) || ((mouse_x % 2 != 0) && (mouse_y % 2 != 0));

            chosen_checker_cell = &board[mouse_y][mouse_x];

            if (!is_white_cell && chosen_checker_cell->checker != NO_CHECKER) {
                if (!last_chosen_cell) {
                    chosen_checker_cell->cell_color = GREEN_;
                    chosen_checker_cell->is_selected = 1;

                    last_chosen_cell = chosen_checker_cell;
                } else {
                    last_chosen_cell->cell_color = DARK;
                    last_chosen_cell->is_selected = 0;

                    chosen_checker_cell->cell_color = GREEN_;
                    chosen_checker_cell->is_selected = 1;

                    last_chosen_cell = chosen_checker_cell;
                } // some problem in stupid logic of get cell, I`m tired, comeback later
            } else {
                last_chosen_cell->cell_color = DARK;
                last_chosen_cell->is_selected = 0;
                last_chosen_cell = NULL;
            }

            if (chosen_checker_cell->checker == NO_CHECKER && last_chosen_cell) {
                move_cell = chosen_checker_cell;
                // chosen_checker_cell = last_chosen_cell;
                // last_chosen_cell = NULL;
            }
        }

        if (move_cell) {
            if (is_valid_move(chosen_checker_cell, move_cell, is_white_move)) {
                move_cell->checker = chosen_checker_cell->checker;

                chosen_checker_cell->is_selected = 0;
                chosen_checker_cell->checker = NO_CHECKER;
                chosen_checker_cell->cell_color = DARK;
            } else if (is_valid_capture(chosen_checker_cell, move_cell, is_white_move)) {

            }

            is_white_move = !is_white_move;
        }

        ClearBackground(WHITE);

        draw_board(board, cell_textures, checker_textures);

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
    UnloadTexture(green_cell);
    UnloadTexture(black_checker);
    UnloadTexture(white_checker);

    return 0;
}
