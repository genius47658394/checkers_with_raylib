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
    NO_CHECKER = 0,
    WHITE_CHECKER = 1,
    BLACK_CHECKER = 2,
} Checker;

typedef struct {
    Rectangle rect;
    Texture2D* cell_texture;
    Checker checker;
    int is_selected;
} Cell;

void debug_cell(Cell* cell) {

}

void debug_rectangle(Rectangle* rect) {
    printf(  "Rectangle {\n"
                    "\tx = %f\n"
                    "\ty = %f\n"
                    "\twidth = %f\n"
                    "\theight = %f\n"
                    "}\n",
                    rect->x, rect->y, rect->width, rect->height);
}

Cell* get_current_cell(Cell(* board)[8]) {
    for (size_t y = 0; y < screen_height / CELL_WIDTH; y++)
        for (size_t x = 0; x < screen_width / CELL_WIDTH; x++)
            if (board[y][x].is_selected == 1)
                return &board[y][x];

    return NULL;
}

int is_rect_equals(Rectangle rect1, Rectangle rect2) {
    return rect1.x == rect2.x && rect1.y == rect2.y &&
            rect1.width == rect2.width && rect1.height == rect2.height;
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

    Cell board[screen_height / CELL_WIDTH][screen_width / CELL_WIDTH];

    for (size_t y = 0; y < screen_height / CELL_WIDTH; y++) {
        for (size_t x = 0; x < screen_width / CELL_WIDTH; x++) {
            int is_white_cell = ((x % 2 == 0) && (y % 2 == 0)) || ((x % 2 != 0) && (y % 2 != 0));

            board[y][x] = (Cell) {
                .rect = (Rectangle) {.x = x * CELL_WIDTH, .y = y * CELL_WIDTH,
                        .width = CELL_WIDTH, .height = CELL_WIDTH},
                .cell_texture = is_white_cell ? &light_cell : &dark_cell,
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

    int is_white_move = 1;

    Cell* move_cell = NULL; // клетка куда чел хочет пойти
    Vector2 last_mouse_pos = {-1, -1};
    Texture2D* last_texture = NULL;

    while (!WindowShouldClose()) {
        BeginTextureMode(render);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse_pos = GetMousePosition();

            int mouse_x = (int) mouse_pos.x / 100;
            int mouse_y = (int) mouse_pos.y / 100;

            if (last_mouse_pos.x == -1 && last_mouse_pos.y == -1 && last_texture == NULL
                && board[mouse_y][mouse_x].checker != NO_CHECKER) {
                last_texture = board[mouse_y][mouse_x].cell_texture;
                board[mouse_y][mouse_x].cell_texture = &green_cell;
                board[mouse_y][mouse_x].is_selected = 1;
                last_mouse_pos = mouse_pos;
            } else if (board[mouse_y][mouse_x].checker != NO_CHECKER) {
                Texture2D* dop_last_texture = board[mouse_y][mouse_x].cell_texture;
                board[mouse_y][mouse_x].cell_texture = &green_cell;
                board[(int) last_mouse_pos.y / 100][(int) last_mouse_pos.x / 100].cell_texture = last_texture;
                board[mouse_y][mouse_x].is_selected = 1;
                last_texture = dop_last_texture;
                last_mouse_pos = mouse_pos; // TODO: fix double green cell
            } else if (board[mouse_y][mouse_x].checker == NO_CHECKER) {
                move_cell = &board[mouse_y][mouse_x];
            }
        }

        Cell* current = get_current_cell(board); // TODO: we can just keep this cell at the top

        if (current && move_cell && move_cell->checker == NO_CHECKER &&
                    ((current->checker == WHITE_CHECKER && is_white_move) ||
                    (current->checker == BLACK_CHECKER && !is_white_move)))
        {
            int predicted_y = is_white_move ? current->rect.y - CELL_WIDTH : current->rect.y + CELL_WIDTH;

            if (predicted_y < 0 || predicted_y > screen_height) predicted_y = -1;

            int predicted_x_left = current->rect.x - CELL_WIDTH;
            int predicted_x_right = current->rect.x + CELL_WIDTH;

            if (predicted_x_left < 0 || predicted_x_left > screen_width) predicted_x_left = -1;
            if (predicted_x_right < 0 || predicted_x_right > screen_width) predicted_x_right = -1;

            Rectangle possible_cell1 = (Rectangle) {predicted_x_left, predicted_y, CELL_WIDTH, CELL_WIDTH};
            Rectangle possible_cell2 = (Rectangle) {predicted_x_right, predicted_y, CELL_WIDTH, CELL_WIDTH};

            printf("\n*********************\n");
            debug_rectangle(&current->rect);
            debug_rectangle(&move_cell->rect);
            debug_rectangle(&possible_cell1);
            debug_rectangle(&possible_cell2);

            if (is_rect_equals(possible_cell1, move_cell->rect) || is_rect_equals(possible_cell2, move_cell->rect))
            {

                move_cell->checker = current->checker;

                current->cell_texture = &dark_cell;
                current->checker = NO_CHECKER;
                current->is_selected = 0;

                if (is_white_move == 1) {
                    is_white_move = 0;
                } else if (is_white_move == 0) {
                    is_white_move = 1;
                }
            }
            else {
                current->is_selected = 0;
                current->cell_texture = &dark_cell;

                current = NULL;
                move_cell = NULL;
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
