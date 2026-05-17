#include "core/state.h"
#include "core/utils.h"
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#pragma GCC diagnostic pop
#include "core/game.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "components/components.h"
#include "systems/registry.h"
#include "systems/systems.h"
#include "prefabs/prefabs.h"
#include "core/assets.h"

bool menu_flag = true;
bool powerup_menu = false;
int level = 1;

void main_menu()
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawTexturePro(
        mainMenuBg,
        (Rectangle){ 0, 0, mainMenuBg.width, mainMenuBg.height },
        (Rectangle){ 0, 0, sw, sh },
        (Vector2){ 0, 0 }, 0.0f, WHITE);

    float bw = sw * 0.25f;
    float bh = sh * 0.08f;
    float gap = bh * 0.4f;
    float x = (sw - bw) / 2.0f;
    float y = (sh - (3 * bh + 2 * gap)) / 2.0f;

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.4f));

    if (GuiButton((Rectangle){ x, y + 0 * (bh + gap), bw, bh }, "New Game")) {
        menu_flag = false;
        powerup_menu = true;
    }
    if (GuiButton((Rectangle){ x, y + 1 * (bh + gap), bw, bh }, "Settings")) {
    }
    GuiButton((Rectangle){ x, y + 2 * (bh + gap), bw, bh }, "Credits");
}

void power_up_menu(){

}

bool battle_inited = false;
bool overworld_inited = false;

void init_overworld()
{
    Entity player = create_entity();
    add_component(player, MASK_PLAYER | MASK_POSITION | MASK_SPRITE| MASK_SPEED);
    position_c[player] = (Vector2){600, 300};
    speed_c[player] = 10.f;
    sprite_c[player].texture = knightSprite;
}


void init_battle()
{
    float grid_w = GRID_SIZE_X * GRID_CELL_SIZE;
       float grid_h = GRID_SIZE_Y * GRID_CELL_SIZE;
       float grid_gap = 80.0f;

       Vector2 gridPos  = { camera.target.x - grid_w / 2, camera.target.y + grid_gap / 2 };
       Vector2 gridPosE = { camera.target.x - grid_w / 2, camera.target.y - grid_gap / 2 - grid_h };

       spawn_grid(gridPos);
       spawn_grid(gridPosE);

       load_map("easy_1.txt");
}


int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    systems_init();

    camera = (Camera2D){0};
    camera.target = (Vector2){600, 300};
    camera_base_offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
    camera.offset = camera_base_offset;
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    load_assets();

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        if (IsWindowResized())
        {
            camera_base_offset = (Vector2){GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
            screenHeight = GetScreenHeight();
            screenWidth = GetScreenWidth();
            camera.zoom = GetScreenHeight() / 1080.0f;
        }
        run_global_systems();
        run_update_systems();

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        if (menu_flag)
        {
            main_menu();
        }
        else
        {
            if (!battle_inited){
                init_battle();
                battle_inited = true;
            }
            if (enemy_count == 0)
            {
                char name[100];
                char* levell;
                sprintf(levell, "%d", level);
                strcpy(name, "easy_");
                strcat(name, levell);
                strcat(name, ".txt");
                //get_back_troops();
                load_map(name);

            }
            DrawTexturePro(
                battlefieldBg,
                (Rectangle){ 0, 0, battlefieldBg.width, battlefieldBg.height },
                (Rectangle){ 0, 0, GetScreenWidth(), GetScreenHeight() },
                (Vector2){ 0, 0 }, 0.0f, WHITE);
        }

        BeginMode2D(camera);
        run_draw_systems();
        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
